#ifndef JACCARD_CALCULATOR_H
#define JACCARD_CALCULATOR_H

#include <unordered_set>
#include <string>

class JaccardCalculator {
public:
    // 计算两个集合的Jaccard相似度
    double calculateSimilarity(const std::unordered_set<std::string>& set1,
                                 const std::unordered_set<std::string>& set2) const;
    
    // 计算两个集合的交集大小
    size_t calculateIntersectionSize(const std::unordered_set<std::string>& set1,
                                       const std::unordered_set<std::string>& set2) const;
    
    // 计算两个集合的并集大小（使用容斥原理）
    size_t calculateUnionSize(const std::unordered_set<std::string>& set1,
                               const std::unordered_set<std::string>& set2) const;
};

#endif // JACCARD_CALCULATOR_H