#pragma once

#include <string>
#include <unordered_set>
#include <vector>

namespace shingling {
    // 生成K-shingle特征集合
    std::unordered_set<std::string> generate_shingles(const std::string& text, int k);
    
    // 从单词列表生成K-shingle
    std::unordered_set<std::string> generate_shingles_from_words(const std::vector<std::string>& words, int k);
    
    // 将文本分割为单词列表
    std::vector<std::string> split_into_words(const std::string& text);
}