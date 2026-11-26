@echo off
rem This is an explicit repository configuration write, not a read-only check.
rem It points this checkout to the versioned hook; it neither scans nor uploads credentials itself.
setlocal
rem install-git-hooks.bat
rem Enables the versioned pre-commit hook via repo-local core.hooksPath.
rem Repo-local only; --global is never touched.
cd /d "%~dp0..\.."
echo [install-git-hooks] repo = %CD%
git config --local core.hooksPath scripts/dev/git-hooks
if errorlevel 1 exit /b 1
echo [OK] core.hooksPath =
git config --get core.hooksPath
echo.
echo Note: Git for Windows does not need the exec bit.
echo       On a Linux clone, after the hook is committed run:
echo           git update-index --chmod=+x scripts/dev/git-hooks/pre-commit
endlocal
