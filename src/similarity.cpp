#include "similarity.h"
#include <algorithm>

namespace similarity {
    size_t calculate_intersection_size(
        const std::unordered_set<std::string>& smaller_set,
        const std::unordered_set<std::string>& larger_set
    ) {
        size_t intersection = 0;
        
        for (const std::string& element : smaller_set) {
            if (larger_set.find(element) != larger_set.end()) {
                ++intersection;
            }
        }
        
        return intersection;
    }
    
    size_t calculate_union_size(
        const std::unordered_set<std::string>& set1,
        const std::unordered_set<std::string>& set2
    ) {
        return set1.size() + set2.size() - calculate_intersection_size(
            set1.size() < set2.size() ? set1 : set2,
            set1.size() < set2.size() ? set2 : set1
        );
    }
    
    double calculate_jaccard_similarity(
        const std::unordered_set<std::string>& set1,
        const std::unordered_set<std::string>& set2
    ) {
        if (set1.empty() && set2.empty()) {
            return 1.0; // 两个空集合相似度为1
        }
        
        size_t union_size = calculate_union_size(set1, set2);
        
        if (union_size == 0) {
            return 0.0;
        }
        
        size_t intersection_size = calculate_intersection_size(
            set1.size() < set2.size() ? set1 : set2,
            set1.size() < set2.size() ? set2 : set1
        );
        
        return static_cast<double>(intersection_size) / static_cast<double>(union_size);
    }
}