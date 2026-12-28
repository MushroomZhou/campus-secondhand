@echo off
rem ============================================================
rem  build.bat - Build the console program (MinGW / g++)
rem  Usage: double-click, or run in cmd from this folder.
rem  Output: campus.exe in the repository root.
rem ============================================================
chcp 65001 >nul
setlocal enabledelayedexpansion
cd /d "%~dp0"

set CXX=g++
where g++ >nul 2>nul
if errorlevel 1 (
    if exist "D:\360Downloads\CodeBlocks\MinGW\bin\g++.exe" (
        set CXX="D:\360Downloads\CodeBlocks\MinGW\bin\g++.exe"
        echo [info] g++ not in PATH, using D:\360Downloads\CodeBlocks\MinGW.
    ) else if exist "C:\Program Files\CodeBlocks\MinGW\bin\g++.exe" (
        set CXX="C:\Program Files\CodeBlocks\MinGW\bin\g++.exe"
        echo [info] g++ not in PATH, using C:\Program Files\CodeBlocks\MinGW.
    ) else (
        echo [ERROR] g++ not found. Install MinGW-w64 or Code::Blocks with MinGW.
        pause
        exit /b 1
    )
)

echo [1/3] Checking sources ...
set MISSING=0
if not exist "src\list.cpp"  ( echo   [missing] src\list.cpp   ^(module A^) & set "MISSING=1" )
if not exist "src\query.cpp" ( echo   [missing] src\query.cpp  ^(module C^) & set "MISSING=1" )
if not exist "src\sort.cpp"  ( echo   [missing] src\sort.cpp   ^(module C^) & set "MISSING=1" )
if not exist "src\stats.cpp" ( echo   [missing] src\stats.cpp  ^(module C^) & set "MISSING=1" )
if not exist "src\crud.cpp"  ( echo   [missing] src\crud.cpp   ^(module D^) & set "MISSING=1" )
if not exist "src\status.cpp" ( echo   [missing] src\status.cpp ^(module D^) & set "MISSING=1" )
if not exist "src\recommend.cpp" ( echo [missing] src\recommend.cpp ^(module D^) & set "MISSING=1" )
if not exist "src\input.cpp" ( echo   [missing] src\input.cpp  ^(module E^) & set "MISSING=1" )
if "!MISSING!"=="1" goto :NEED_FILES

echo [2/3] Compiling ...
%CXX% -std=c++17 -O2 -Wall -Wextra -Iinclude src\*.cpp -o campus.exe -static -finput-charset=UTF-8 -fexec-charset=UTF-8
if errorlevel 1 (
    echo.
    echo [ERROR] Compile failed. See messages above.
    pause
    exit /b 1
)

echo [3/3] Done. Output: campus.exe
echo.
echo Run it with:  run.bat
pause
exit /b 0

:NEED_FILES
echo.
echo [WARN] Some modules are not in the repo yet.
echo        The full program cannot link until those files arrive.
echo        You can still build the B module test with tests\build_test_B.bat
echo.
pause
exit /b 2
