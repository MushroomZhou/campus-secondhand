@echo off
setlocal
rem ============================================================
rem  run.bat - Launch campus.exe with the script directory as CWD
rem  Works both in the repository root and inside the Release folder.
rem ============================================================
chcp 65001 >nul
cd /d "%~dp0"

if not exist "campus.exe" (
    echo [ERROR] campus.exe not found in this folder.
    echo         If running from source, please run build.bat first.
    echo         If you downloaded the Release zip, make sure you extracted all files first.
    pause
    exit /b 1
)

if not exist "data\items.txt" (
    echo [WARN] data\items.txt not found next to campus.exe.
    echo        The program can still start; you can type another file path or add items manually.
    echo.
)

campus.exe
exit /b %errorlevel%