@echo off
rem ============================================================
rem  build_test_B.bat - Build the module test for fileio + ui.
rem  Uses src\list.cpp when module A has pushed it,
rem  otherwise falls back to tests\stub_list.cpp (temporary).
rem ============================================================
chcp 65001 >nul
setlocal
cd /d "%~dp0.."

set CXX=g++
where %CXX% >nul 2>nul
if errorlevel 1 set CXX="C:\Program Files\CodeBlocks\MinGW\bin\g++.exe"

set LISTSRC=tests\stub_list.cpp
if exist "src\list.cpp" (
    set LISTSRC=src\list.cpp
    echo [info] src\list.cpp found, using the real list module.
) else (
    echo [info] src\list.cpp missing, using tests\stub_list.cpp for self-test.
)

%CXX% -std=c++17 -Wall -Iinclude src\fileio.cpp src\ui.cpp %LISTSRC% tests\test_B.cpp -o tests\test_B.exe -static -finput-charset=UTF-8 -fexec-charset=UTF-8
if errorlevel 1 (
    echo.
    echo [ERROR] Build failed.
    pause
    exit /b 1
)

echo.
echo [OK] tests\test_B.exe built.
echo      Auto mode : tests\test_B.exe --auto
echo      Demo mode : tests\test_B.exe
pause