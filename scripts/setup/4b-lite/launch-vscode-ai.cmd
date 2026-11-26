@echo off
rem 历史 4b-lite 的 AI 账号启动壳：设置本机网络代理，读取旁侧 route active.cmd，再启动独立 VS Code 资料。
rem 工作区必须明确传入；VS Code 与扩展目录取调用方环境或当前用户路径，不携带开发者机器配置。
rem Launch a separate VS Code window as the current (AI) account.
rem No secrets are stored here; the model key stays behind gateway 4010.
rem Proxy configuration is inherited from the caller; no developer endpoint is preset.
if not defined NO_PROXY set "NO_PROXY=localhost,127.0.0.1,::1"
set http_proxy=%HTTP_PROXY%
set https_proxy=%HTTPS_PROXY%
set no_proxy=%NO_PROXY%

rem First argument: workspace folder. The caller also writes client-route.active.cmd
rem next to this file with the resolved route; other locations come from caller configuration.
set "WORKSPACE=%~1"
set "CRED_BASE_URL="
set "CRED_PLACEHOLDER="
set "CRED_MODEL="
set "CRED_WINDOWS_SANDBOX="
if exist "%~dp0client-route.active.cmd" call "%~dp0client-route.active.cmd"
if not defined WORKSPACE (
  echo Provide a workspace folder as the first argument.
  exit /b 2
)
rem Set CRED_CODE_EXE to an installed Code.exe, or resolve Code.exe from PATH.
if not defined CRED_CODE_EXE for %%I in (Code.exe) do set "CRED_CODE_EXE=%%~$PATH:I"
if not defined CRED_CODE_EXE (
  echo Set CRED_CODE_EXE or put Code.exe on PATH.
  exit /b 2
)
if not defined CRED_EXTENSIONS_DIR set "CRED_EXTENSIONS_DIR=%USERPROFILE%\.vscode-ai\extensions"

rem 有路由才刷新 Codex 配置；刷新失败直接退出 2，不继续带部分新配置启动。无路由沿用已有配置。
if defined CRED_BASE_URL (
  "%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass ^
    -File "%~dp0Set-AiCodexConfig.ps1" -CodexHome "%USERPROFILE%\.codex" ^
    -BaseUrl "%CRED_BASE_URL%" -Placeholder "%CRED_PLACEHOLDER%" -Model "%CRED_MODEL%" ^
    -WindowsSandbox "%CRED_WINDOWS_SANDBOX%"
  if errorlevel 1 (
    echo [%date% %time%] codex config refresh failed; not launching>>"%TEMP%\cred-ai-launch.log"
    exit /b 2
  )
) else (
  echo [%date% %time%] route args missing; keeping existing Codex config>>"%TEMP%\cred-ai-launch.log"
)

rem 当前 cmd 身份就是 AI 身份；这里不执行账号切换，隔离资料目录不等价于建立 OS 访问控制。
start "" "%CRED_CODE_EXE%" --use-env-proxy --new-window ^
  --user-data-dir="%USERPROFILE%\AppData\Roaming\CodeAI" ^
  --extensions-dir="%CRED_EXTENSIONS_DIR%" ^
  "%WORKSPACE%"
