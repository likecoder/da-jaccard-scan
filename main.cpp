#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

#include "text_processor.h"
#include "shingler.h"
#include "jaccard_calculator.h"
#include "file_finder.h"

// 显示帮助信息
void showHelp() {
    std::cout << "文本查重与相似度计算工具（基于Jaccard相似系数）\n";
    std::cout << "使用方法：\n";
    std::cout << "1. 比对两个文件的相似度：\n";
    std::cout << "   jaccard-scan --file1 <文件1路径> --file2 <文件2路径> [--k <K值> ]\n";
    std::cout << "2. 比对源文件与文件夹内所有文件的相似度：\n";
    std::cout << "   jaccard-scan --source <源文件路径> --folder <文件夹路径> [--k <K值> ]\n";
    std::cout << "\n参数说明：\n";
    std::cout << "  --file1 <文件路径>   第一个要比对的文件路径\n";
    std::cout << "  --file2 <文件路径>   第二个要比对的文件路径\n";
    std::cout << "  --source <文件路径>  源文件路径\n";
    std::cout << "  --folder <文件夹路径> 要扫描的文件夹路径\n";
    std::cout << "  --k <K值>             K-Shingling的K值（默认值：3）\n";
    std::cout << "  --help                 显示帮助信息\n";
    std::cout << "\n示例：\n";
    std::cout << "  1. 比对两个文件的相似度：\n";
    std::cout << "     jaccard-scan --file1 document1.txt --file2 document2.txt\n";
    std::cout << "\n";
    std::cout << "  2. 比对源文件与文件夹内所有文件的相似度：\n";
    std::cout << "     jaccard-scan --source reference.txt --folder documents\n";
    std::cout << "\n";
    std::cout << "  3. 使用自定义K值（K=2）：\n";
    std::cout << "     jaccard-scan --file1 document1.txt --file2 document2.txt --k 2\n";
}

// 解析命令行参数
class CommandLineParser {
public:
    CommandLineParser(int argc, char* argv[]) {
        for (int i = 1; i < argc; ++i) {
            std::string arg(argv[i]);
            if (arg == "--file1" && i + 1 < argc) {
                file1Path = argv[++i];
                mode = 1; // 比对两个文件的模式
            } else if (arg == "--file2" && i + 1 < argc) {
                file2Path = argv[++i];
            } else if (arg == "--source" && i + 1 < argc) {
                sourceFile = argv[++i];
                mode = 2; // 比对源文件与文件夹的模式
            } else if (arg == "--folder" && i + 1 < argc) {
                folderPath = argv[++i];
            } else if (arg == "--k" && i + 1 < argc) {
                kValue = std::stoi(argv[++i]);
            } else if (arg == "--help") {
                showHelp();
                exit(0);
            } else {
                std::cerr << "错误：未知参数：" << arg << "\n";
                showHelp();
                exit(1);
            }
        }
        
        // 验证参数是否完整
        if (mode == 1) {
            if (file1Path.empty() || file2Path.empty()) {
                std::cerr << "错误：比对两个文件模式需要提供--file1和--file2参数\n";
                showHelp();
                exit(1);
            }
        } else if (mode == 2) {
            if (sourceFile.empty() || folderPath.empty()) {
                std::cerr << "错误：比对源文件与文件夹模式需要提供--source和--folder参数\n";
                showHelp();
                exit(1);
            }
        } else {
            std::cerr << "错误：未指定工作模式\n";
            showHelp();
            exit(1);
        }
        
        // 验证K值是否有效
        if (kValue <= 0) {
            std::cerr << "错误：K值必须大于0\n";
            showHelp();
            exit(1);
        }
    }
    
    int getMode() const { return mode; }
    std::string getFile1Path() const { return file1Path; }
    std::string getFile2Path() const { return file2Path; }
    std::string getSourceFile() const { return sourceFile; }
    std::string getFolderPath() const { return folderPath; }
    int getKValue() const { return kValue; }
    
private:
    int mode = 0; // 0: 未指定，1: 比对两个文件，2: 比对源文件与文件夹
    std::string file1Path;
    std::string file2Path;
    std::string sourceFile;
    std::string folderPath;
    int kValue = 3; // 默认K值为3
};

// 处理两个文件的比对
void processTwoFiles(const std::string& file1Path, const std::string& file2Path, int kValue) {
    try {
        // 初始化各个模块
        TextProcessor textProcessor;
        Shingler shingler(kValue);
        JaccardCalculator jaccardCalculator;
        
        // 读取并预处理第一个文件
        std::string text1 = textProcessor.readFile(file1Path);
        std::string preprocessedText1 = textProcessor.preprocessText(text1);
        
        // 读取并预处理第二个文件
        std::string text2 = textProcessor.readFile(file2Path);
        std::string preprocessedText2 = textProcessor.preprocessText(text2);
        
        // 提取K-Shingles
        std::unordered_set<std::string> shingles1 = shingler.getShingles(preprocessedText1);
        std::unordered_set<std::string> shingles2 = shingler.getShingles(preprocessedText2);
        
        // 计算相似度
        double similarity = jaccardCalculator.calculateSimilarity(shingles1, shingles2);
        
        // 输出结果
        std::cout << "文件1：" << file1Path << "\n";
        std::cout << "文件2：" << file2Path << "\n";
        std::cout << "K值：" << kValue << "\n";
        std::cout << "相似度：" << std::fixed << std::setprecision(4) << similarity * 100 << "%\n";
        
    } catch (const std::exception& e) {
        std::cerr << "错误：" << e.what() << "\n";
        exit(1);
    }
}

// 处理源文件与文件夹的比对
void processSourceAndFolder(const std::string& sourceFile, const std::string& folderPath, int kValue) {
    try {
        // 初始化各个模块
        TextProcessor textProcessor;
        Shingler shingler(kValue);
        JaccardCalculator jaccardCalculator;
        FileFinder fileFinder;
        
        // 读取并预处理源文件
        std::string sourceText = textProcessor.readFile(sourceFile);
        std::string preprocessedSourceText = textProcessor.preprocessText(sourceText);
        std::unordered_set<std::string> sourceShingles = shingler.getShingles(preprocessedSourceText);
        
        // 查找文件夹内的所有文本文件
        std::vector<std::string> textFiles = fileFinder.findTextFiles(folderPath);
        
        if (textFiles.empty()) {
            std::cout << "未在文件夹" << folderPath << "中找到任何文本文件\n";
            return;
        }
        
        // 存储每个文件的相似度结果
        std::vector<std::pair<std::string, double>> similarityResults;
        
        // 逐个比对源文件与文件夹内的文本文件
        for (const std::string& filePath : textFiles) {
            try {
                // 读取并预处理目标文件
                std::string targetText = textProcessor.readFile(filePath);
                std::string preprocessedTargetText = textProcessor.preprocessText(targetText);
                std::unordered_set<std::string> targetShingles = shingler.getShingles(preprocessedTargetText);
                
                // 计算相似度
                double similarity = jaccardCalculator.calculateSimilarity(sourceShingles, targetShingles);
                
                // 添加到结果列表
                similarityResults.emplace_back(filePath, similarity);
                
            } catch (const std::exception& e) {
                std::cerr << "警告：无法处理文件" << filePath << "：" << e.what() << "\n";
            }
        }
        
        // 按相似度从高到低排序
        std::sort(similarityResults.begin(), similarityResults.end(), 
            [](const std::pair<std::string, double>& a, const std::pair<std::string, double>& b) {
                return a.second > b.second;
            });
        
        // 输出结果
        std::cout << "源文件：" << sourceFile << "\n";
        std::cout << "目标文件夹：" << folderPath << "\n";
        std::cout << "K值：" << kValue << "\n";
        std::cout << "比对结果（按相似度从高到低排序）：\n";
        std::cout << "--------------------------------------------------------\n";
        std::cout << std::setw(40) << std::left << "文件名" << std::setw(20) << std::right << "相似度" << "\n";
        std::cout << "--------------------------------------------------------\n";
        
        for (const auto& result : similarityResults) {
            std::cout << std::setw(40) << std::left << result.first.substr(result.first.find_last_of("\\/") + 1) 
                      << std::setw(20) << std::right << std::fixed << std::setprecision(4) << result.second * 100 << "%" << "\n";
        }
        
    } catch (const std::exception& e) {
        std::cerr << "错误：" << e.what() << "\n";
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    // 检查是否有命令行参数
    if (argc == 1) {
        showHelp();
        return 0;
    }
    
    // 解析命令行参数
    CommandLineParser parser(argc, argv);
    
    // 执行相应的操作
    if (parser.getMode() == 1) {
        // 处理两个文件的比对
        processTwoFiles(parser.getFile1Path(), parser.getFile2Path(), parser.getKValue());
    } else if (parser.getMode() == 2) {
        // 处理源文件与文件夹的比对
        processSourceAndFolder(parser.getSourceFile(), parser.getFolderPath(), parser.getKValue());
    }
    
    return 0;
}
