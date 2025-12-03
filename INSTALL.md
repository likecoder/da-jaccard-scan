# 安装指南

本指南将帮助您在Windows系统上安装和编译文本查重与相似度计算工具。

## 依赖要求

### 1. C++编译器
您需要安装支持C++17的编译器。推荐以下选项：

#### 选项A：Visual Studio 2022（推荐）
- 下载地址：https://visualstudio.microsoft.com/zh-hans/vs/
- 安装时选择"使用C++的桌面开发"工作负载
- 确保勾选以下组件：
  - MSVC v143 - VS 2022 C++ x64/x86 生成工具
  - Windows 11 SDK（或Windows 10 SDK）
  - C++ CMake 工具 for Windows

#### 选项B：MinGW-w64
- 下载地址：https://www.mingw-w64.org/
- 推荐版本：GCC 12.2.0 或更高版本
- 确保选择支持C++17的版本

### 2. CMake
- 下载地址：https://cmake.org/download/
- 推荐版本：3.16 或更高版本
- 安装时选择"Add CMake to the system PATH"选项

## 安装步骤

### 步骤1：安装Visual Studio 2022

1. 下载Visual Studio 2022安装程序
2. 运行安装程序，选择"使用C++的桌面开发"工作负载
3. 在右侧组件列表中，确保勾选以下组件：
   - MSVC v143 - VS 2022 C++ x64/x86 生成工具
   - Windows 11 SDK（版本号根据您的系统选择）
   - C++ CMake 工具 for Windows
4. 点击"安装"按钮，等待安装完成

### 步骤2：安装CMake

1. 下载CMake Windows安装程序（.msi文件）
2. 运行安装程序
3. 在"Install Options"页面，选择"Add CMake to the system PATH for all users"或"Add CMake to the system PATH for current user"
4. 点击"Next"，选择安装目录，然后点击"Install"
5. 等待安装完成

### 步骤3：验证安装

1. 打开命令提示符（cmd）或PowerShell
2. 运行以下命令验证CMake安装：
   ```bash
   cmake --version
   ```
   如果显示CMake版本信息，则安装成功

3. 运行以下命令验证MSVC编译器安装：
   ```bash
   cl
   ```
   如果显示编译器信息，则安装成功

## 编译项目

### 方法1：使用构建脚本（推荐）

1. 双击运行 `build.bat` 文件
2. 脚本将自动创建构建目录、配置CMake并编译项目
3. 编译成功后，可执行文件将生成在 `build\Release\` 目录下

### 方法2：手动编译

1. 打开命令提示符，进入项目根目录
2. 创建构建目录：
   ```bash
   mkdir build
   cd build
   ```

3. 配置CMake：
   ```bash
   cmake .. -G "Visual Studio 17 2022" -A x64
   ```
   如果您使用的是其他Visual Studio版本，请修改生成器名称，例如：
   - Visual Studio 2019：`-G "Visual Studio 16 2019"`
   - Visual Studio 2017：`-G "Visual Studio 15 2017"`

4. 编译项目：
   ```bash
   cmake --build . --config Release
   ```

5. 编译成功后，可执行文件将生成在 `build\Release\` 目录下

## 运行测试

### 方法1：使用测试脚本

1. 双击运行 `test_tool.bat` 文件
2. 脚本将自动创建测试文件、运行各种测试用例并清理测试文件

### 方法2：手动运行测试

1. 编译项目后，进入 `build\Release\` 目录
2. 运行以下命令显示帮助信息：
   ```bash
   jaccard-scan --help
   ```

3. 比较两个文件的相似度：
   ```bash
   jaccard-scan compare file1.txt file2.txt
   ```

4. 扫描目录中的所有文本文件：
   ```bash
   jaccard-scan scan source.txt directory/
   ```

## 常见问题

### 问题1：找不到CMake命令

**解决方案：**
- 确保在安装CMake时选择了"Add CMake to the system PATH"选项
- 如果已安装但仍找不到命令，可能需要重启命令提示符或计算机
- 手动将CMake安装目录添加到系统环境变量PATH中

### 问题2：找不到MSVC编译器

**解决方案：**
- 确保在安装Visual Studio时选择了"使用C++的桌面开发"工作负载
- 确保勾选了"MSVC v143 - VS 2022 C++ x64/x86 生成工具"组件
- 尝试使用Visual Studio的"x64 Native Tools Command Prompt"命令提示符

### 问题3：编译失败

**解决方案：**
- 确保安装了所有必要的依赖
- 尝试删除build目录并重新编译
- 检查错误信息，根据错误提示进行修复
- 如果使用MinGW编译器，可能需要修改CMake配置

### 问题4：运行时找不到DLL文件

**解决方案：**
- 确保将MSVC运行时库添加到系统PATH中
- 对于Visual Studio 2022，运行时库通常位于：`C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Redist\MSVC\14.36.32532\x64\Microsoft.VC143.CRT\`
- 或者将所需的DLL文件复制到可执行文件所在目录

## 技术支持

如果您在安装或使用过程中遇到问题，请：

1. 检查本指南中的常见问题部分
2. 查看项目的README.md文件获取详细使用说明
3. 检查命令输出中的错误信息
4. 确保所有依赖都已正确安装

## 许可证

MIT License