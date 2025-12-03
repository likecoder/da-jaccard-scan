#include "text_processor.h"
#include <fstream>
#include <cctype>
#include <sstream>

TextProcessor::TextProcessor() {
    // 初始化停用词集合
    stopWords = {
        "a", "an", "and", "are", "as", "at", "be", "but", "by",
        "for", "if", "in", "into", "is", "it", "no", "not", "of",
        "on", "or", "such", "that", "the", "their", "then", "there",
        "these", "they", "this", "to", "was", "will", "with"
    };
}

std::string TextProcessor::readFile(const std::string& filename) const {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件: " + filename);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string TextProcessor::preprocessText(const std::string& text) const {
    std::string result;
    result.reserve(text.size());
    
    bool lastWasSpace = false;
    for (char c : text) {
        // 转换为小写
        char lowerC = std::tolower(static_cast<unsigned char>(c));
        
        // 检查是否为字母或空格
        if (std::isalpha(static_cast<unsigned char>(lowerC))) {
            result += lowerC;
            lastWasSpace = false;
        } else if (std::isspace(static_cast<unsigned char>(c))) {
            if (!lastWasSpace && !result.empty()) {
                result += ' ';
                lastWasSpace = true;
            }
        }
        // 其他字符（标点、数字、特殊字符）都忽略
    }
    
    // 移除最后的空格
    if (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }
    
    // 过滤停用词
    std::stringstream ss(result);
    std::string word;
    std::string filteredResult;
    
    while (ss >> word) {
        if (!isStopWord(word)) {
            if (!filteredResult.empty()) {
                filteredResult += ' ';
            }
            filteredResult += word;
        }
    }
    
    return filteredResult;
}

bool TextProcessor::isStopWord(const std::string& word) const {
    return stopWords.find(word) != stopWords.end();
}