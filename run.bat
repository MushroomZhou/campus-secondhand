@echo off
rem ============================================================
rem  run.bat - Start the program from the repository root.
rem  The program looks for data\items.txt relative to the
rem  working directory, so we cd to this folder first.
rem ============================================================
chcp 65001 >nul
cd /d "%~dp0"

if not exist campus.exe (
    echo [ERROR] campus.exe not found.
    echo         Run build.bat first.
    pause
    exit /b 1
)

if not exist data\items.txt (
    echo [WARN] data\items.txt not found.
    echo        Start the program and type another path, or restore the sample data.
    echo.
)

campus.exe