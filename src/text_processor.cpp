#include "text_processor.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <vector>

// 静态停用词集合
static std::unordered_set<std::string> g_stopwords = {
    "the", "and", "of", "to", "a", "in", "for", "is", "on", "that",
    "with", "as", "was", "it", "at", "by", "an", "this", "from", "not",
    "but", "be", "are", "or", "which", "so", "what", "there", "we", "you",
    "have", "will", "can", "all", "if", "when", "about", "who", "said",
    "one", "do", "its", "time", "no", "up", "out", "other", "some", "could",
    "them", "than", "then", "first", "any", "work", "may", "such", "like",
    "how", "use", "her", "two", "more", "these", "want", "way", "look",
    "first", "also", "new", "because", "day", "more", "give", "tell",
    "good", "our", "under", "name", "very", "through", "back", "after",
    "thing", "little", "only", "round", "man", "year", "came", "show",
    "every", "good", "me", "give", "our", "under", "name", "very",
    "through", "back", "after", "thing", "little", "only", "round", "man",
    "year", "came", "show", "every", "good", "me", "give", "our",
    "under", "name", "very", "through", "back", "after", "thing", "little",
    "only", "round", "man", "year", "came", "show", "every"
};

std::string text_processor::preprocess_text(const std::string& raw_text) {
    std::string processed;
    processed.reserve(raw_text.size());
    
    bool in_space = false;
    
    for (char c : raw_text) {
        // 转换为小写
        char lower_c = std::tolower(static_cast<unsigned char>(c));
        
        // 检查是否为字母或空格
        if (std::isalpha(static_cast<unsigned char>(lower_c)) || lower_c == ' ') {
            if (lower_c == ' ') {
                if (!in_space && !processed.empty()) {
                    processed.push_back(' ');
                    in_space = true;
                }
            } else {
                processed.push_back(lower_c);
                in_space = false;
            }
        }
        // 其他字符（标点、数字、特殊字符）直接忽略
    }
    
    // 去除末尾的空格
    if (!processed.empty() && processed.back() == ' ') {
        processed.pop_back();
    }
    
    // 停用词过滤
    std::istringstream iss(processed);
    std::vector<std::string> words;
    std::string word;
    
    while (iss >> word) {
        if (g_stopwords.find(word) == g_stopwords.end()) {
            words.push_back(word);
        }
    }
    
    // 重新构建文本
    processed.clear();
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) {
            processed += ' ';
        }
        processed += words[i];
    }
    
    return processed;
}

std::unordered_set<std::string> text_processor::load_stopwords(const std::string& stopwords_file) {
    std::unordered_set<std::string> stopwords;
    std::ifstream file(stopwords_file);
    
    if (file.is_open()) {
        std::string word;
        while (file >> word) {
            stopwords.insert(word);
        }
        file.close();
    }
    
    return stopwords;
}

void text_processor::set_stopwords(const std::unordered_set<std::string>& stopwords) {
    g_stopwords = stopwords;
}