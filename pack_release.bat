@echo off
rem ============================================================
rem  pack_release.bat - Build the M4 release package.
rem  Produces: release\campus-secondhand-v1.0\  and a zip.
rem  Run only after build.bat succeeds (all modules merged).
rem ============================================================
chcp 65001 >nul
setlocal enabledelayedexpansion
cd /d "%~dp0"

set NAME=campus-secondhand-v1.0
set OUT=release
set PKG=%OUT%\%NAME%

if not exist "%OUT%" mkdir "%OUT%"
if exist "%PKG%" rmdir /s /q "%PKG%"
mkdir "%PKG%"
mkdir "%PKG%\data"
mkdir "%PKG%\docs"

echo [1/4] Building ...
if not exist campus.exe (
    echo [ERROR] campus.exe not found. Run build.bat first.
    pause
    exit /b 1
)

echo [2/4] Copying files ...
copy /y campus.exe            "%PKG%\"            >nul
copy /y run.bat               "%PKG%\"            >nul
copy /y README.md             "%PKG%\"            >nul
copy /y data\items.txt        "%PKG%\data\"       >nul
if exist "docs\编译运行说明.md" copy /y "docs\编译运行说明.md" "%PKG%\docs\" >nul
if exist "docs\数据文件格式.md" copy /y "docs\数据文件格式.md" "%PKG%\docs\" >nul
if exist "docs\AI使用说明.md"   copy /y "docs\AI使用说明.md"   "%PKG%\docs\" >nul

echo [3/4] Writing version note ...
(
    echo 校园二手物品交易管理系统 v1.0
    echo 构建日期: %date% %time%
    echo 编译器: %CXX%
    echo.
    echo 运行方法: 双击 run.bat, 或在本目录执行 campus.exe
    echo 数据文件: data\items.txt
) > "%PKG%\版本说明.txt"

echo [4/4] Zipping ...
if exist "%OUT%\%NAME%.zip" del /q "%OUT%\%NAME%.zip"
powershell -NoProfile -Command "Compress-Archive -Path '%PKG%\*' -DestinationPath '%OUT%\%NAME%.zip' -Force"

echo.
echo Done.
echo   Folder: %PKG%
echo   Zip   : %OUT%\%NAME%.zip
echo.
echo Next: copy the folder to a clean path (e.g. D:\test\) and
echo        double-click run.bat to verify it works outside the repo.
pause