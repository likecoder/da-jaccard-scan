#include "similarity.h"
#include <iostream>
#include <cassert>
#include <unordered_set>

using namespace similarity;

void test_intersection_size() {
    std::cout << "测试交集大小计算...";
    
    std::unordered_set<std::string> set1 = {"a", "b", "c", "d"};
    std::unordered_set<std::string> set2 = {"c", "d", "e", "f"};
    
    assert(calculate_intersection_size(set1, set2) == 2);
    assert(calculate_intersection_size(set2, set1) == 2);
    
    // 测试空集
    std::unordered_set<std::string> empty_set;
    assert(calculate_intersection_size(set1, empty_set) == 0);
    assert(calculate_intersection_size(empty_set, set2) == 0);
    assert(calculate_intersection_size(empty_set, empty_set) == 0);
    
    // 测试完全相同的集合
    assert(calculate_intersection_size(set1, set1) == 4);
    
    // 测试没有交集的集合
    std::unordered_set<std::string> set3 = {"x", "y", "z"};
    assert(calculate_intersection_size(set1, set3) == 0);
    
    std::cout << "通过\n";
}

void test_union_size() {
    std::cout << "测试并集大小计算...";
    
    std::unordered_set<std::string> set1 = {"a", "b", "c", "d"};
    std::unordered_set<std::string> set2 = {"c", "d", "e", "f"};
    
    assert(calculate_union_size(set1, set2) == 6);
    assert(calculate_union_size(set2, set1) == 6);
    
    // 测试空集
    std::unordered_set<std::string> empty_set;
    assert(calculate_union_size(set1, empty_set) == 4);
    assert(calculate_union_size(empty_set, set2) == 4);
    assert(calculate_union_size(empty_set, empty_set) == 0);
    
    // 测试完全相同的集合
    assert(calculate_union_size(set1, set1) == 4);
    
    // 测试没有交集的集合
    std::unordered_set<std::string> set3 = {"x", "y", "z"};
    assert(calculate_union_size(set1, set3) == 7);
    
    std::cout << "通过\n";
}

void test_jaccard_similarity() {
    std::cout << "测试Jaccard相似度计算...";
    
    std::unordered_set<std::string> set1 = {"a", "b", "c", "d"};
    std::unordered_set<std::string> set2 = {"c", "d", "e", "f"};
    
    // 预期相似度: 2 / 6 = 0.3333
    double similarity = calculate_jaccard_similarity(set1, set2);
    assert(similarity > 0.3332 && similarity < 0.3334);
    
    // 测试完全相同的集合
    similarity = calculate_jaccard_similarity(set1, set1);
    assert(similarity == 1.0);
    
    // 测试没有交集的集合
    std::unordered_set<std::string> set3 = {"x", "y", "z"};
    similarity = calculate_jaccard_similarity(set1, set3);
    assert(similarity == 0.0);
    
    // 测试空集
    std::unordered_set<std::string> empty_set;
    similarity = calculate_jaccard_similarity(empty_set, empty_set);
    assert(similarity == 1.0);
    
    similarity = calculate_jaccard_similarity(set1, empty_set);
    assert(similarity == 0.0);
    
    // 测试子集
    std::unordered_set<std::string> subset = {"a", "b"};
    similarity = calculate_jaccard_similarity(set1, subset);
    assert(similarity == 0.5);
    
    std::cout << "通过\n";
}

int main(int argc, char* argv[]) {
    if (argc != 2 || std::string(argv[1]) != "similarity") {
        std::cerr << "用法: test_jaccard_scan similarity" << std::endl;
        return 1;
    }
    
    test_intersection_size();
    test_union_size();
    test_jaccard_similarity();
    
    std::cout << "所有相似度计算测试通过!" << std::endl;
    return 0;
}