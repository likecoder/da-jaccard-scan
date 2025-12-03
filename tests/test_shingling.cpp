#include "shingling.h"
#include <iostream>
#include <cassert>
#include <unordered_set>

using namespace shingling;

void test_split_into_words() {
    std::cout << "测试文本分割为单词...";
    
    std::string test_text = "Hello world this is a test";
    std::vector<std::string> words = split_into_words(test_text);
    
    assert(words.size() == 6);
    assert(words[0] == "Hello");
    assert(words[1] == "world");
    assert(words[2] == "this");
    assert(words[3] == "is");
    assert(words[4] == "a");
    assert(words[5] == "test");
    
    std::cout << "通过\n";
}

void test_generate_shingles_from_words() {
    std::cout << "测试从单词生成Shingle...";
    
    std::vector<std::string> words = {"hello", "world", "this", "is", "a", "test"};
    
    // 测试k=2
    std::unordered_set<std::string> shingles_k2 = generate_shingles_from_words(words, 2);
    assert(shingles_k2.size() == 5);
    assert(shingles_k2.count("hello world") == 1);
    assert(shingles_k2.count("world this") == 1);
    assert(shingles_k2.count("this is") == 1);
    assert(shingles_k2.count("is a") == 1);
    assert(shingles_k2.count("a test") == 1);
    
    // 测试k=3
    std::unordered_set<std::string> shingles_k3 = generate_shingles_from_words(words, 3);
    assert(shingles_k3.size() == 4);
    assert(shingles_k3.count("hello world this") == 1);
    assert(shingles_k3.count("world this is") == 1);
    assert(shingles_k3.count("this is a") == 1);
    assert(shingles_k3.count("is a test") == 1);
    
    // 测试k=1
    std::unordered_set<std::string> shingles_k1 = generate_shingles_from_words(words, 1);
    assert(shingles_k1.size() == 6);
    
    // 测试k大于单词数量
    std::unordered_set<std::string> shingles_k10 = generate_shingles_from_words(words, 10);
    assert(shingles_k10.empty());
    
    // 测试k=0
    std::unordered_set<std::string> shingles_k0 = generate_shingles_from_words(words, 0);
    assert(shingles_k0.empty());
    
    std::cout << "通过\n";
}

void test_generate_shingles() {
    std::cout << "测试从文本生成Shingle...";
    
    std::string test_text = "hello world this is a test";
    
    // 测试k=2
    std::unordered_set<std::string> shingles_k2 = generate_shingles(test_text, 2);
    assert(shingles_k2.size() == 5);
    
    // 测试k=3
    std::unordered_set<std::string> shingles_k3 = generate_shingles(test_text, 3);
    assert(shingles_k3.size() == 4);
    
    std::cout << "通过\n";
}

int main(int argc, char* argv[]) {
    if (argc != 2 || std::string(argv[1]) != "shingling") {
        std::cerr << "用法: test_jaccard_scan shingling" << std::endl;
        return 1;
    }
    
    test_split_into_words();
    test_generate_shingles_from_words();
    test_generate_shingles();
    
    std::cout << "所有Shingling测试通过!" << std::endl;
    return 0;
}