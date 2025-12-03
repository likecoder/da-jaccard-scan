@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo 文本查重工具 - 示例文档测试
echo ==========================================
echo.

REM 检查可执行文件是否存在
if not exist "build\Release\jaccard-scan.exe" (
    echo 错误: 未找到可执行文件，请先运行 build.bat 编译项目
    echo.
    echo 编译步骤:
    echo 1. 安装 Visual Studio 2022 和 CMake
    echo 2. 双击运行 build.bat
    echo 3. 等待编译完成
    echo.
    pause
    exit /b 1
)

set EXECUTABLE=build\Release\jaccard-scan.exe
set EXAMPLES_DIR=examples

echo 示例文档目录: %EXAMPLES_DIR%
 echo 源文件: source.txt
 echo 相似文件: similar.txt (与源文件完全相同)
 echo 部分相似文件: partial.txt (与源文件部分相似)
 echo 不同文件: different.txt (与源文件完全不同)
echo.

echo 1. 比较源文件和相似文件...
echo ------------------------------------------
!EXECUTABLE! compare %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%\similar.txt
if errorlevel 1 (
    echo 错误: 比较失败
    pause
    exit /b 1
)
echo.

echo 2. 比较源文件和部分相似文件...
echo ------------------------------------------
!EXECUTABLE! compare %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%\partial.txt
if errorlevel 1 (
    echo 错误: 比较失败
    pause
    exit /b 1
)
echo.

echo 3. 比较源文件和不同文件...
echo ------------------------------------------
!EXECUTABLE! compare %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%\different.txt
if errorlevel 1 (
    echo 错误: 比较失败
    pause
    exit /b 1
)
echo.

echo 4. 扫描示例目录中的所有文件...
echo ------------------------------------------
!EXECUTABLE! scan %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%
if errorlevel 1 (
    echo 错误: 扫描失败
    pause
    exit /b 1
)
echo.

echo 5. 使用不同的K值进行比较...
echo ------------------------------------------
echo 使用 K=2:
!EXECUTABLE! -k 2 compare %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%\partial.txt
echo.

echo 使用 K=4:
!EXECUTABLE! -k 4 compare %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%\partial.txt
echo.

echo 6. 使用详细模式...
echo ------------------------------------------
!EXECUTABLE! -V compare %EXAMPLES_DIR%\source.txt %EXAMPLES_DIR%\similar.txt
echo.

echo ==========================================
echo 示例测试完成！
echo ==========================================
echo.
echo 更多使用方法:
 echo   !EXECUTABLE! --help    显示完整帮助信息
 echo   !EXECUTABLE! scan source.txt your_directory/    扫描您自己的目录
 echo.
pause