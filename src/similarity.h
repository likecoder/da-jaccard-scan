#pragma once

#include <unordered_set>
#include <string>
#include <vector>
#include <utility>

namespace similarity {
    // 计算Jaccard相似度系数
    double calculate_jaccard_similarity(
        const std::unordered_set<std::string>& set1,
        const std::unordered_set<std::string>& set2
    );
    
    // 计算两个集合的交集大小
    size_t calculate_intersection_size(
        const std::unordered_set<std::string>& smaller_set,
        const std::unordered_set<std::string>& larger_set
    );
    
    // 计算并集大小（使用容斥原理）
    size_t calculate_union_size(
        const std::unordered_set<std::string>& set1,
        const std::unordered_set<std::string>& set2
    );
}