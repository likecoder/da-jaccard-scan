# Jaccard-Scan - 文本查重与相似度计算工具

一个基于Jaccard相似系数算法的高效文本查重工具，使用C++语言编写，充分利用STL容器特性以保证运行效率。

## 功能特性

### 1. 文本预处理模块
- **统一小写转换**：将所有英文字符转换为小写格式
- **移除特殊字符**：彻底移除标点符号、特殊字符以及数字
- **空白字符压缩**：将连续出现的空白字符压缩为单个空格
- **停用词过滤**：内置英文停用词列表，自动去除无实际语义的高频虚词

### 2. K-Shingling特征提取
- 采用N元语法模型对清洗后的文本进行切分
- 提取连续的K个单词作为一个特征项（Shingle）
- 允许用户通过参数配置K的具体数值（默认值：2）
- 使用无序集合（unordered_set）存储特征项，自动实现去重

### 3. Jaccard相似度计算
- 依据Jaccard系数定义计算两个文档特征集合的交集与并集之比
- 应用容斥原理优化并集计算，避免构建巨大的并集容器
- 时间复杂度优化为O(min(n, m))，其中n和m为两个集合的大小

### 4. 批量处理与用户交互
- **单文件比对模式**：直接比对两个指定文件的相似度
- **批量处理模式**：指定源文件和目标文件夹，自动扫描并比对所有文本文件
- 结果按相似度从高到低排序输出
- 支持常见文本文件格式（txt, md, html, cpp, py等）

## 技术实现

### 核心算法

**Jaccard相似系数**：
```
J(A, B) = |A ∩ B| / |A ∪ B|
```

其中：
- A和B分别为两个文档的特征集合
- |A ∩ B| 是两个集合的交集大小
- |A ∪ B| 是两个集合的并集大小
- 使用容斥原理计算并集：|A ∪ B| = |A| + |B| - |A ∩ B|

**K-Shingling**：
将文本转换为连续的K个单词组成的序列。例如，对于K=2：
```
原始文本："the quick brown fox jumps over the lazy dog"
Shingles:  "the quick", "quick brown", "brown fox", "fox jumps", 
           "jumps over", "over the", "the lazy", "lazy dog"
```

### 代码结构

```
├── TextPreprocessor  # 文本预处理类
│   ├── preprocess()  # 文本清洗
│   └── tokenize()    # 分词与停用词过滤
├── KShingling        # K-Shingling特征提取类
│   └── generateShingles()
├── JaccardSimilarity # Jaccard相似度计算类
│   └── calculate()
├── FileHandler       # 文件处理类
│   ├── readFile()
│   └── getTextFilesInDirectory()
└── main.cpp          # 主程序（命令行解析与调度）
```

## 编译与安装

### 依赖要求
- C++17或更高版本的编译器
- CMake 3.10或更高版本

### 编译步骤

1. 创建构建目录：
```bash
mkdir build
cd build
```

2. 生成Makefile：
```bash
cmake ..
```

3. 编译项目：
```bash
cmake --build .
```

4. 可执行文件将生成在 `bin/` 目录下：
```bash
../bin/jaccard-scan
```

## 使用方法

### 命令行参数

```
jaccard-scan <文件1> <文件2> [-k <K值>]
jaccard-scan <源文件> <目标文件夹> -b [-k <K值>]
```

**参数说明**：
- `-k <K值>`：设置K-Shingling的K值（默认值：2）
- `-b`：启用批量处理模式
- `-h`：显示帮助信息

### 使用示例

#### 1. 比对两个文件
```bash
jaccard-scan doc1.txt doc2.txt
```

输出示例：
```
文件比对结果：
----------------------------------------
文件1：doc1.txt
文件2：doc2.txt
K值：2
相似度：78.5423%
```

#### 2. 使用自定义K值比对
```bash
jaccard-scan doc1.txt doc2.txt -k 3
```

#### 3. 批量比对文件夹
```bash
jaccard-scan original.txt documents/ -b
```

输出示例：
```
批量处理结果（与 original.txt 的相似度）：
----------------------------------------
92.3456% - documents/similar_doc.txt
67.8901% - documents/related_doc.txt
12.3456% - documents/unrelated_doc.txt
```

#### 4. 批量比对并使用自定义K值
```bash
jaccard-scan original.txt documents/ -b -k 4
```

## 性能优化

1. **内存优化**：使用unordered_set存储特征项，避免重复存储
2. **计算优化**：通过容斥原理避免构建大型并集集合
3. **时间优化**：遍历较小的集合来计算交集，减少比较次数
4. **IO优化**：使用高效的文件读取方式

## 内置停用词列表

工具内置了常见的英文停用词，包括：
- 冠词：a, an, the
- 介词：in, on, at, to, for等
- 代词：i, you, he, she, it等
- 助动词：is, are, was, were, have等
- 其他高频虚词：and, or, but, this, that等

## 支持的文件格式

- 纯文本文件：.txt
- 文档文件：.md, .pdf（需文本提取）
- 网页文件：.html, .htm
- 源代码文件：.cpp, .h, .java, .py, .js等
- 数据文件：.csv, .json, .xml

## 注意事项

1. 工具目前主要针对英文文本进行优化
2. 对于非英文文本，停用词过滤功能可能不适用
3. K值的选择会影响相似度计算结果：
   - 较小的K值（如1）更关注单个词的出现
   - 较大的K值（如3-5）更关注短语和上下文
4. 对于非常短的文本，可能需要调整K值以获得有意义的结果

## 扩展功能建议

1. 支持多语言停用词
2. 实现文本长度归一化
3. 添加图形化界面
4. 支持更多文件格式（如PDF, DOCX）
5. 实现增量式比对，提高重复比对效率
6. 添加阈值过滤，只输出相似度高于特定值的结果

## 许可证

MIT License

## 贡献

欢迎提交Issue和Pull Request来改进这个工具。
