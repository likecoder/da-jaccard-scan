#include "shingler.h"
#include <sstream>

Shingler::Shingler(int k) : k(k) {
    if (k <= 0) {
        throw std::invalid_argument("K值必须大于0");
    }
}

void Shingler::setK(int k) {
    if (k <= 0) {
        throw std::invalid_argument("K值必须大于0");
    }
    this->k = k;
}

std::unordered_set<std::string> Shingler::getShingles(const std::string& text) const {
    std::unordered_set<std::string> shingles;
    
    std::vector<std::string> words = splitTextToWords(text);
    int wordCount = words.size();
    
    if (wordCount < k) {
        // 如果单词数量少于K，无法生成Shingles
        return shingles;
    }
    
    // 生成所有连续的K个单词组合
    for (int i = 0; i <= wordCount - k; ++i) {
        std::string shingle;
        for (int j = 0; j < k; ++j) {
            if (j > 0) {
                shingle += " ";
            }
            shingle += words[i + j];
        }
        shingles.insert(shingle);
    }
    
    return shingles;
}

std::vector<std::string> Shingler::splitTextToWords(const std::string& text) const {
    std::vector<std::string> words;
    std::stringstream ss(text);
    std::string word;
    
    while (ss >> word) {
        words.push_back(word);
    }
    
    return words;
}