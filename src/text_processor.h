#pragma once

#include <string>
#include <unordered_set>

namespace text_processor {
    // 文本预处理函数
    std::string preprocess_text(const std::string& raw_text);
    
    // 加载停用词表
    std::unordered_set<std::string> load_stopwords(const std::string& stopwords_file = "stopwords.txt");
    
    // 设置停用词表
    void set_stopwords(const std::unordered_set<std::string>& stopwords);
}