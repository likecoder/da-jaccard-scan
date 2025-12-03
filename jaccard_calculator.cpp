#include "jaccard_calculator.h"

// 计算两个集合的Jaccard相似度
double JaccardCalculator::calculateSimilarity(const std::unordered_set<std::string>& set1,
                                                  const std::unordered_set<std::string>& set2) const {
    if (set1.empty() && set2.empty()) {
        // 两个空集合的相似度定义为1.0
        return 1.0;
    } else if (set1.empty() || set2.empty()) {
        // 其中一个集合为空，相似度为0.0
        return 0.0;
    }
    
    size_t intersectionSize = calculateIntersectionSize(set1, set2);
    size_t unionSize = calculateUnionSize(set1, set2);
    
    return static_cast<double>(intersectionSize) / static_cast<double>(unionSize);
}

// 计算两个集合的交集大小
size_t JaccardCalculator::calculateIntersectionSize(const std::unordered_set<std::string>& set1,
                                                        const std::unordered_set<std::string>& set2) const {
    // 选择较小的集合作为遍历对象，提高效率
    const std::unordered_set<std::string>& smallerSet = (set1.size() <= set2.size()) ? set1 : set2;
    const std::unordered_set<std::string>& largerSet = (set1.size() > set2.size()) ? set1 : set2;
    
    size_t intersectionSize = 0;
    for (const std::string& element : smallerSet) {
        if (largerSet.find(element) != largerSet.end()) {
            intersectionSize++;
        }
    }
    
    return intersectionSize;
}

// 计算两个集合的并集大小（使用容斥原理）
size_t JaccardCalculator::calculateUnionSize(const std::unordered_set<std::string>& set1,
                                                const std::unordered_set<std::string>& set2) const {
    // 容斥原理：|A ∪ B| = |A| + |B| - |A ∩ B|
    return set1.size() + set2.size() - calculateIntersectionSize(set1, set2);
}
