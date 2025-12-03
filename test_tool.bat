@echo off
setlocal enabledelayedexpansion

echo ==========================================
echo 文本查重工具 - 功能测试
echo ==========================================
echo.

REM 检查可执行文件是否存在
if not exist "build\Release\jaccard-scan.exe" (
    echo 错误: 未找到可执行文件，请先运行 build.bat 编译项目
    pause
    exit /b 1
)

set EXECUTABLE=build\Release\jaccard-scan.exe

echo 1. 测试帮助信息...
echo ------------------------------------------
!EXECUTABLE! --help
if errorlevel 1 (
    echo 错误: 帮助信息测试失败
    pause
    exit /b 1
)
echo.

REM 创建测试文件
echo 创建测试文件...
echo.

REM 测试文件1: 原始文本
echo "The quick brown fox jumps over the lazy dog. This is a test document for similarity calculation." > test1.txt

REM 测试文件2: 与test1.txt高度相似
echo "The quick brown fox jumps over the lazy dog. This is a test document for similarity calculation." > test2.txt

REM 测试文件3: 与test1.txt部分相似
echo "A quick brown cat jumps over the wall. This is another test document." > test3.txt

REM 测试文件4: 与test1.txt完全不同
echo "Hello world! This is a completely different document. It has no similarity to the original." > test4.txt

REM 创建测试目录
if not exist "test_dir" mkdir test_dir
copy test2.txt test_dir\similar.txt >nul
copy test3.txt test_dir\partial.txt >nul
copy test4.txt test_dir\different.txt >nul

echo 2. 测试两个文件比较...
echo ------------------------------------------
echo 比较 test1.txt 和 test2.txt (高度相似):
!EXECUTABLE! compare test1.txt test2.txt
if errorlevel 1 (
    echo 错误: 文件比较测试失败
    pause
    exit /b 1
)
echo.

echo 比较 test1.txt 和 test3.txt (部分相似):
!EXECUTABLE! compare test1.txt test3.txt
if errorlevel 1 (
    echo 错误: 文件比较测试失败
    pause
    exit /b 1
)
echo.

echo 比较 test1.txt 和 test4.txt (完全不同):
!EXECUTABLE! compare test1.txt test4.txt
if errorlevel 1 (
    echo 错误: 文件比较测试失败
    pause
    exit /b 1
)
echo.

echo 3. 测试目录扫描功能...
echo ------------------------------------------
echo 扫描 test_dir 目录:
!EXECUTABLE! scan test1.txt test_dir
if errorlevel 1 (
    echo 错误: 目录扫描测试失败
    pause
    exit /b 1
)
echo.

echo 4. 测试自定义K值...
echo ------------------------------------------
echo 使用 K=2 比较文件:
!EXECUTABLE! -k 2 compare test1.txt test2.txt
if errorlevel 1 (
    echo 错误: K值测试失败
    pause
    exit /b 1
)
echo.

echo 使用 K=4 比较文件:
!EXECUTABLE! -k 4 compare test1.txt test2.txt
if errorlevel 1 (
    echo 错误: K值测试失败
    pause
    exit /b 1
)
echo.

echo 5. 测试详细模式...
echo ------------------------------------------
echo 使用详细模式比较文件:
!EXECUTABLE! -V compare test1.txt test2.txt
if errorlevel 1 (
    echo 错误: 详细模式测试失败
    pause
    exit /b 1
)
echo.

REM 清理测试文件
echo 清理测试文件...
del test1.txt test2.txt test3.txt test4.txt
rmdir /s /q test_dir

echo ==========================================
echo 所有测试通过！
echo ==========================================
echo.
pause