# 编译指南

## 方法一：使用CMake（推荐）

### 前提条件
1. 安装CMake 3.10或更高版本
   - 下载地址：https://cmake.org/download/
2. 安装C++编译器（如MSVC、GCC或Clang）
   - Windows：安装Visual Studio 2019或更高版本
   - Linux：安装build-essential包
   - macOS：安装Xcode Command Line Tools

### 编译步骤

1. **打开命令提示符**
   - Windows：使用Visual Studio开发者命令提示符
   - Linux/macOS：使用终端

2. **导航到项目目录**
   ```bash
   cd d:\Code\C\da\jaccard-scan\c
   ```

3. **创建并进入构建目录**
   ```bash
   mkdir build
   cd build
   ```

4. **生成构建文件**
   ```bash
   cmake ..
   ```

5. **编译项目**
   ```bash
   cmake --build . --config Release
   ```

6. **查找可执行文件**
   编译完成后，可执行文件将位于 `bin/` 目录下：
   ```bash
   ../bin/jaccard-scan.exe  # Windows
   ../bin/jaccard-scan      # Linux/macOS
   ```

## 方法二：直接使用编译器

### 使用MSVC（Windows）

1. 打开Visual Studio开发者命令提示符
2. 导航到项目目录
3. 编译：
   ```bash
   cl /EHsc /std:c++17 main.cpp /Fe:bin\jaccard-scan.exe
   ```

### 使用GCC（Linux/macOS）

1. 打开终端
2. 导航到项目目录
3. 编译：
   ```bash
   g++ -std=c++17 main.cpp -o bin/jaccard-scan -lstdc++fs
   ```

### 使用Clang（Linux/macOS）

1. 打开终端
2. 导航到项目目录
3. 编译：
   ```bash
   clang++ -std=c++17 main.cpp -o bin/jaccard-scan -lstdc++fs
   ```

## 常见问题

### 1. 找不到cmake命令
- 确保CMake已正确安装并添加到系统PATH
- 或者使用完整路径调用CMake，例如：`C:\Program Files\CMake\bin\cmake.exe`

### 2. 编译器错误
- 确保安装了支持C++17的编译器
- 对于MSVC，确保使用的是Visual Studio 2019或更高版本

### 3. filesystem库链接错误
- 在某些编译器上，可能需要显式链接filesystem库
- GCC/Clang：添加 `-lstdc++fs` 标志
- MSVC：通常不需要额外链接

## 验证编译成功

编译完成后，运行以下命令验证：
```bash
bin/jaccard-scan -h
```

如果显示帮助信息，则编译成功。
