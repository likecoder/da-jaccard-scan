@echo off
setlocal enabledelayedexpansion

REM 构建脚本 for jaccard-scan
REM 使用 CMake 和 MSVC 编译项目

echo ==========================================
echo 文本查重与相似度计算工具 - 构建脚本
echo ==========================================
echo.

REM 检查是否安装了 CMake
cmake --version >nul 2>&1
if errorlevel 1 (
    echo 错误: 未找到 CMake，请先安装 CMake 3.16+
    echo 下载地址: https://cmake.org/download/
    pause
    exit /b 1
)

REM 检查是否安装了 MSVC
where cl >nul 2>&1
if errorlevel 1 (
    echo 错误: 未找到 MSVC 编译器，请先安装 Visual Studio
    echo 下载地址: https://visualstudio.microsoft.com/
    pause
    exit /b 1
)

REM 创建构建目录
if not exist "build" mkdir build
cd build

echo 正在配置 CMake...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo 错误: CMake 配置失败
    pause
    exit /b 1
)

echo.
echo 正在编译项目...
cmake --build . --config Release
if errorlevel 1 (
    echo 错误: 编译失败
    pause
    exit /b 1
)

echo.
echo ==========================================
echo 构建成功！
echo ==========================================
echo.
echo 可执行文件位置: build\Release\jaccard-scan.exe
echo 测试可执行文件位置: build\tests\Release\test_jaccard_scan.exe
echo.
echo 使用方法:
 echo   jaccard-scan --help    显示帮助信息
 echo   jaccard-scan compare file1.txt file2.txt    比较两个文件
 echo   jaccard-scan scan source.txt directory/    扫描目录
 echo.
echo 运行测试:
 echo   ctest -C Release
 echo.
pause