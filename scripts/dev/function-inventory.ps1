# 仅解析仓库内PowerShell源码AST；不执行被解析脚本，不访问账号或用户凭据。
param([Parameter(Mandatory=$true)][string]$Root)
$ErrorActionPreference='Stop'
$items=@();$issues=@();$embedded=@()
Get-ChildItem -LiteralPath (Join-Path $Root 'src/pipeline') -Recurse -File -Filter '*.ps1' | Sort-Object FullName | ForEach-Object {
    $tokens=$null;$errors=$null
    $text=[IO.File]::ReadAllText($_.FullName).Replace("`r`n","`n")
    $bytes=[IO.File]::ReadAllBytes($_.FullName)
    $bomBytes=if($bytes.Length -ge 3 -and $bytes[0] -eq 239 -and $bytes[1] -eq 187 -and $bytes[2] -eq 191){3}else{0}
    $tree=[System.Management.Automation.Language.Parser]::ParseInput($text,[ref]$tokens,[ref]$errors)
    $file=$_.FullName.Substring($Root.TrimEnd('\','/').Length+1).Replace('\','/')
    foreach($error in $errors){$issues+=@{file=$file;line=$error.Extent.StartLineNumber;message=$error.ErrorId}}
    $nodes=$tree.FindAll({param($node) $node -is [System.Management.Automation.Language.FunctionDefinitionAst] -or $node -is [System.Management.Automation.Language.FunctionMemberAst] -or $node -is [System.Management.Automation.Language.ScriptBlockExpressionAst]},$true)
    foreach($node in $nodes){
        $named=$node -isnot [System.Management.Automation.Language.ScriptBlockExpressionAst]
        $name=if($named){$node.Name}else{'<scriptblock>'}
        $body=if($named){$node.Body}else{$node.ScriptBlock}
        $calls=@()
        foreach($call in $body.FindAll({param($child) $child -is [System.Management.Automation.Language.CommandAst] -or $child -is [System.Management.Automation.Language.InvokeMemberExpressionAst]},$true)){
            $nested=$false;$ancestor=$call.Parent
            while($ancestor -and $ancestor -ne $body){
                if($ancestor -is [System.Management.Automation.Language.FunctionDefinitionAst] -or $ancestor -is [System.Management.Automation.Language.ScriptBlockExpressionAst]){$nested=$true;break}
                $ancestor=$ancestor.Parent
            }
            if($nested){continue}
            if($call -is [System.Management.Automation.Language.CommandAst]){ $nameOfCall=$call.GetCommandName();if(!$nameOfCall){$nameOfCall='<dynamic-command>'} }
            else{$nameOfCall=$call.Expression.Extent.Text+'::'+$call.Member.Extent.Text}
            $calls+=$nameOfCall
        }
        $calls=@($calls | Sort-Object -Unique)
        # PowerShell位置为UTF-16字符偏移；清单统一为归一化UTF-8字节偏移，避免中文前缀截断函数。
        $startByte=$bomBytes+[Text.Encoding]::UTF8.GetByteCount($text.Substring(0,$node.Extent.StartOffset))
        $endByte=$bomBytes+[Text.Encoding]::UTF8.GetByteCount($text.Substring(0,$node.Extent.EndOffset))
        $items+=@{file=$file;name=$name;kind=if($named){'definition'}else{'scriptblock'};line=$node.Extent.StartLineNumber;endLine=$node.Extent.EndLineNumber;start=$startByte;end=$endByte;calls=$calls;signature=if($named){'function '+$name}else{'<scriptblock>'}}
    }
    foreach($command in $tree.FindAll({param($node) $node -is [System.Management.Automation.Language.CommandAst] -and $node.GetCommandName() -eq 'Add-Type'},$true)){
        foreach($element in $command.CommandElements){
            if($element -is [System.Management.Automation.Language.StringConstantExpressionAst] -and $element.Value.Contains('{')){
                $contentOffset=$element.Extent.Text.IndexOf($element.Value,[StringComparison]::Ordinal)
                if($contentOffset -lt 0){$issues+=@{file=$file;line=$element.Extent.StartLineNumber;message='embedded_source_not_literal'};continue}
                $prefix=$text.Substring(0,$element.Extent.StartOffset+$contentOffset)
                $embedded+=@{file=$file;line=1+($prefix.ToCharArray() | Where-Object {$_ -eq "`n"}).Count;start=$bomBytes+[Text.Encoding]::UTF8.GetByteCount($prefix);source=$element.Value}
            }
        }
    }
}
@{symbols=$items;errors=$issues;embedded=$embedded} | ConvertTo-Json -Depth 12 -Compress
