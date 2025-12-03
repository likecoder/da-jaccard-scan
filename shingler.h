#ifndef SHINGLER_H
#define SHINGLER_H

#include <string>
#include <unordered_set>
#include <vector>

class Shingler {
public:
    explicit Shingler(int k = 3);
    
    // 设置K值
    void setK(int k);
    
    // 从预处理后的文本中提取K-Shingles
    std::unordered_set<std::string> getShingles(const std::string& text) const;
    
private:
    int k;
    
    // 将文本拆分为单词列表
    std::vector<std::string> splitTextToWords(const std::string& text) const;
};

#endif // SHINGLER_H