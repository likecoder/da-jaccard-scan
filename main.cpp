#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include <map>
#include <iomanip>

namespace fs = std::filesystem;

// 停用词列表
const std::unordered_set<std::string> STOP_WORDS = {
    "a", "an", "the", "and", "or", "but", "is", "are", "was", "were",
    "in", "on", "at", "to", "for", "of", "with", "by", "from", "as",
    "this", "that", "these", "those", "i", "you", "he", "she", "it",
    "we", "they", "me", "him", "her", "us", "them", "my", "your", "his",
    "her", "its", "our", "their", "am", "be", "been", "being", "have",
    "has", "had", "do", "does", "did", "will", "would", "shall", "should",
    "may", "might", "can", "could", "must", "what", "which", "who", "whom",
    "whose", "when", "where", "why", "how", "all", "any", "both", "each",
    "few", "more", "most", "other", "some", "such", "no", "nor", "not",
    "only", "own", "same", "so", "than", "too", "very", "s", "t", "don",
    "now"
};

// 文本预处理类
class TextPreprocessor {
public:
    static std::string preprocess(const std::string& text) {
        std::string result;
        bool inWhitespace = false;
        
        for (char c : text) {
            // 转换为小写
            c = std::tolower(c);
            
            // 移除标点符号、特殊字符和数字
            if (!std::isalpha(c) && !std::isspace(c)) {
                continue;
            }
            
            // 压缩连续空白字符
            if (std::isspace(c)) {
                if (!inWhitespace) {
                    result += ' ';
                    inWhitespace = true;
                }
            } else {
                result += c;
                inWhitespace = false;
            }
        }
        
        return result;
    }
    
    static std::vector<std::string> tokenize(const std::string& text) {
        std::vector<std::string> tokens;
        std::string token;
        
        for (char c : text) {
            if (std::isspace(c)) {
                if (!token.empty()) {
                    // 过滤停用词
                    if (STOP_WORDS.find(token) == STOP_WORDS.end()) {
                        tokens.push_back(token);
                    }
                    token.clear();
                }
            } else {
                token += c;
            }
        }
        
        if (!token.empty() && STOP_WORDS.find(token) == STOP_WORDS.end()) {
            tokens.push_back(token);
        }
        
        return tokens;
    }
};

// K-Shingling特征提取类
class KShingling {
public:
    static std::unordered_set<std::string> generateShingles(const std::vector<std::string>& tokens, int k) {
        std::unordered_set<std::string> shingles;
        
        if (tokens.size() < k) {
            return shingles;
        }
        
        for (size_t i = 0; i <= tokens.size() - k; ++i) {
            std::string shingle;
            for (int j = 0; j < k; ++j) {
                if (j > 0) {
                    shingle += " ";
                }
                shingle += tokens[i + j];
            }
            shingles.insert(shingle);
        }
        
        return shingles;
    }
};

// Jaccard相似度计算类
class JaccardSimilarity {
public:
    static double calculate(const std::unordered_set<std::string>& set1, const std::unordered_set<std::string>& set2) {
        if (set1.empty() && set2.empty()) {
            return 1.0;
        }
        
        // 计算交集大小
        size_t intersection = 0;
        for (const std::string& element : set1) {
            if (set2.find(element) != set2.end()) {
                intersection++;
            }
        }
        
        // 计算并集大小（容斥原理）
        size_t unionSize = set1.size() + set2.size() - intersection;
        
        if (unionSize == 0) {
            return 0.0;
        }
        
        return static_cast<double>(intersection) / unionSize;
    }
};

// 文件处理类
class FileHandler {
public:
    static std::string readFile(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("无法打开文件: " + filePath);
        }
        
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        return content;
    }
    
    static std::unordered_set<std::string> getTextFilesInDirectory(const std::string& directory) {
        std::unordered_set<std::string> textFiles;
        
        for (const auto& entry : fs::directory_iterator(directory)) {
            if (entry.is_regular_file()) {
                std::string extension = entry.path().extension().string();
                std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
                
                // 支持常见的文本文件扩展名
                if (extension == ".txt" || extension == ".md" || extension == ".html" || 
                    extension == ".htm" || extension == ".csv" || extension == ".json" ||
                    extension == ".xml" || extension == ".cpp" || extension == ".h" ||
                    extension == ".java" || extension == ".py" || extension == ".js") {
                    textFiles.insert(entry.path().string());
                }
            }
        }
        
        return textFiles;
    }
};

// 相似度结果结构体
struct SimilarityResult {
    std::string filePath;
    double similarity;
    
    SimilarityResult(std::string path, double sim) : filePath(std::move(path)), similarity(sim) {}
    
    // 按相似度降序排序
    bool operator<(const SimilarityResult& other) const {
        return similarity > other.similarity;
    }
};

// 打印帮助信息
void printHelp() {
    std::cout << "文本查重与相似度计算工具（基于Jaccard系数）" << std::endl;
    std::cout << "使用方法：" << std::endl;
    std::cout << "  1. 比对两个文件：" << std::endl;
    std::cout << "     jaccard-scan <文件1> <文件2> [-k <K值>]" << std::endl;
    std::cout << "  2. 批量比对文件夹：" << std::endl;
    std::cout << "     jaccard-scan <源文件> <目标文件夹> -b [-k <K值>]" << std::endl;
    std::cout << std::endl;
    std::cout << "参数说明：" << std::endl;
    std::cout << "  -k <K值>    设置K-Shingling的K值（默认值：2）" << std::endl;
    std::cout << "  -b          启用批量处理模式" << std::endl;
    std::cout << "  -h          显示帮助信息" << std::endl;
    std::cout << std::endl;
    std::cout << "示例：" << std::endl;
    std::cout << "  jaccard-scan doc1.txt doc2.txt" << std::endl;
    std::cout << "  jaccard-scan doc1.txt docs/ -b -k 3" << std::endl;
}

int main(int argc, char* argv[]) {
    try {
        // 解析命令行参数
        std::vector<std::string> args(argv, argv + argc);
        int k = 2;
        bool batchMode = false;
        std::string file1, file2;
        
        size_t i = 1;
        while (i < args.size()) {
            if (args[i] == "-k" && i + 1 < args.size()) {
                k = std::stoi(args[i + 1]);
                if (k < 1) {
                    std::cerr << "错误：K值必须大于0" << std::endl;
                    return 1;
                }
                i += 2;
            } else if (args[i] == "-b") {
                batchMode = true;
                i++;
            } else if (args[i] == "-h") {
                printHelp();
                return 0;
            } else {
                if (file1.empty()) {
                    file1 = args[i];
                } else if (file2.empty()) {
                    file2 = args[i];
                } else {
                    std::cerr << "错误：参数过多" << std::endl;
                    printHelp();
                    return 1;
                }
                i++;
            }
        }
        
        if (file1.empty() || file2.empty()) {
            std::cerr << "错误：缺少必要参数" << std::endl;
            printHelp();
            return 1;
        }
        
        // 读取并预处理源文件
        std::string content1 = FileHandler::readFile(file1);
        std::string preprocessed1 = TextPreprocessor::preprocess(content1);
        std::vector<std::string> tokens1 = TextPreprocessor::tokenize(preprocessed1);
        std::unordered_set<std::string> shingles1 = KShingling::generateShingles(tokens1, k);
        
        if (batchMode) {
            // 批量处理模式
            if (!fs::is_directory(file2)) {
                std::cerr << "错误：" << file2 << " 不是有效的目录" << std::endl;
                return 1;
            }
            
            std::unordered_set<std::string> textFiles = FileHandler::getTextFilesInDirectory(file2);
            if (textFiles.empty()) {
                std::cout << "目录中没有找到文本文件" << std::endl;
                return 0;
            }
            
            std::vector<SimilarityResult> results;
            
            for (const std::string& filePath : textFiles) {
                if (filePath == file1) {
                    continue; // 跳过源文件本身
                }
                
                try {
                    std::string content = FileHandler::readFile(filePath);
                    std::string preprocessed = TextPreprocessor::preprocess(content);
                    std::vector<std::string> tokens = TextPreprocessor::tokenize(preprocessed);
                    std::unordered_set<std::string> shingles = KShingling::generateShingles(tokens, k);
                    
                    double similarity = JaccardSimilarity::calculate(shingles1, shingles);
                    results.emplace_back(filePath, similarity);
                } catch (const std::exception& e) {
                    std::cerr << "警告：无法处理文件 " << filePath << " - " << e.what() << std::endl;
                }
            }
            
            // 按相似度排序
            std::sort(results.begin(), results.end());
            
            // 输出结果
            std::cout << "批量处理结果（与 " << file1 << " 的相似度）：" << std::endl;
            std::cout << "----------------------------------------" << std::endl;
            for (const auto& result : results) {
                std::cout << std::fixed << std::setprecision(4) << result.similarity * 100 << "% - " << result.filePath << std::endl;
            }
        } else {
            // 单文件比对模式
            if (!fs::is_regular_file(file2)) {
                std::cerr << "错误：" << file2 << " 不是有效的文件" << std::endl;
                return 1;
            }
            
            std::string content2 = FileHandler::readFile(file2);
            std::string preprocessed2 = TextPreprocessor::preprocess(content2);
            std::vector<std::string> tokens2 = TextPreprocessor::tokenize(preprocessed2);
            std::unordered_set<std::string> shingles2 = KShingling::generateShingles(tokens2, k);
            
            double similarity = JaccardSimilarity::calculate(shingles1, shingles2);
            
            std::cout << "文件比对结果：" << std::endl;
            std::cout << "----------------------------------------" << std::endl;
            std::cout << "文件1：" << file1 << std::endl;
            std::cout << "文件2：" << file2 << std::endl;
            std::cout << "K值：" << k << std::endl;
            std::cout << "相似度：" << std::fixed << std::setprecision(4) << similarity * 100 << "%" << std::endl;
        }
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "错误：" << e.what() << std::endl;
        return 1;
    }
}
