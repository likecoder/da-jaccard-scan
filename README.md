# 文本查重与相似度计算工具（JaccardScan）

JaccardScan是一个基于C++语言开发的文本查重与相似度计算工具，它使用Jaccard相似系数算法来衡量两个文本之间的相似度。

## 主要功能

1. **文本预处理**：将文本转换为小写，移除标点符号、数字和特殊字符，压缩空白字符，并过滤停用词。
2. **K-Shingling特征提取**：使用N元语法模型提取连续的K个单词作为特征项，支持用户配置K值。
3. **Jaccard相似度计算**：计算两个文本特征集合的交集与并集之比，使用容斥原理优化并集计算性能。
4. **批量处理**：支持两种工作模式：
   - 直接比对两个指定文件的相似度
   - 指定一个源文件和一个目标文件夹，自动扫描并比对文件夹内所有文本文件与源文件的相似度
5. **结果排序**：批量处理时，将结果按相似度从高到低排序输出。

## 技术特点

- **高效性能**：充分利用C++ STL容器的特性，特别是无序集合（unordered_set），以提高运行效率。
- **模块化设计**：将不同功能模块封装在独立的类中，代码结构清晰，易于维护和扩展。
- **灵活配置**：支持用户自定义K-Shingling的K值，以适应不同的文本相似度计算需求。
- **友好的命令行接口**：提供清晰的参数说明和帮助信息，支持多种工作模式。

## 构建与安装

### 构建要求

- C++17标准支持
- CMake 3.10或更高版本
- 兼容的C++编译器（如GCC、Clang、MSVC）

### 构建步骤

1. **克隆项目**：
   ```bash
   git clone <项目仓库地址>
   cd jaccard-scan
   ```

2. **创建构建目录**：
   ```bash
   mkdir build
   cd build
   ```

3. **运行CMake**：
   ```bash
   cmake ..
   ```

4. **编译项目**：
   ```bash
   make
   ```

5. **安装（可选）**：
   ```bash
   sudo make install
   ```

## 使用方法

### 命令行参数

```bash
文本查重与相似度计算工具（基于Jaccard相似系数）
使用方法：
1. 比对两个文件的相似度：
   jaccard-scan --file1 <文件1路径> --file2 <文件2路径> [--k <K值> ]
2. 比对源文件与文件夹内所有文件的相似度：
   jaccard-scan --source <源文件路径> --folder <文件夹路径> [--k <K值> ]

参数说明：
  --file1 <文件路径>   第一个要比对的文件路径
  --file2 <文件路径>   第二个要比对的文件路径
  --source <文件路径>  源文件路径
  --folder <文件夹路径> 要扫描的文件夹路径
  --k <K值>             K-Shingling的K值（默认值：3）
  --help                 显示帮助信息

示例：
  1. 比对两个文件的相似度：
     jaccard-scan --file1 document1.txt --file2 document2.txt

  2. 比对源文件与文件夹内所有文件的相似度：
     jaccard-scan --source reference.txt --folder documents

  3. 使用自定义K值（K=2）：
     jaccard-scan --file1 document1.txt --file2 document2.txt --k 2
```

### 工作模式

#### 1. 比对两个文件的相似度

使用`--file1`和`--file2`参数指定两个要比对的文件路径。例如：

```bash
jaccard-scan --file1 document1.txt --file2 document2.txt
```

工具将输出两个文件的相似度百分比。

#### 2. 比对源文件与文件夹内所有文件的相似度

使用`--source`参数指定源文件路径，使用`--folder`参数指定要扫描的文件夹路径。例如：

```bash
jaccard-scan --source reference.txt --folder documents
```

工具将自动扫描文件夹内的所有文本文件，并逐个与源文件计算相似度。结果将按相似度从高到低排序输出。

#### 3. 自定义K值

使用`--k`参数指定K-Shingling的K值。例如：

```bash
jaccard-scan --file1 document1.txt --file2 document2.txt --k 2
```

默认K值为3。

## 项目结构

```
jaccard-scan/
├── CMakeLists.txt          # CMake配置文件
├── README.md               # 项目说明文档
├── main.cpp                # 主函数，命令行参数解析和模块调度
├── text_processor.h        # 文本处理器类头文件
├── text_processor.cpp      # 文本处理器类实现
├── shingler.h              # K-Shingling类头文件
├── shingler.cpp            # K-Shingling类实现
├── jaccard_calculator.h   # Jaccard计算器类头文件
├── jaccard_calculator.cpp # Jaccard计算器类实现
├── file_finder.h           # 文件查找器类头文件
└── file_finder.cpp         # 文件查找器类实现
```

## 模块说明

### 1. 文本处理器（TextProcessor）

负责文本的读取和预处理。预处理包括：
- 将所有英文字符转换为小写
- 移除文本中的标点符号、特殊字符和数字
- 将连续出现的空白字符压缩为单个空格
- 过滤停用词（无实际语义的高频虚词）

### 2. K-Shingling（Shingler）

负责从预处理后的文本中提取K-Shingles特征项。K-Shingling是一种特征提取技术，它将文本拆分为连续的K个单词的组合。

### 3. Jaccard计算器（JaccardCalculator）

负责计算两个文本特征集合的Jaccard相似度。Jaccard相似系数定义为两个集合的交集大小与并集大小之比。

### 4. 文件查找器（FileFinder）

负责扫描指定文件夹内的所有文本文件。支持的文本文件类型包括：.txt, .text, .md, .markdown, .cpp, .h, .c, .hpp, .java, .py, .js, .html, .css, .xml, .json等。

## 许可证

本项目采用MIT许可证。

## 作者

[你的姓名或团队名称]
