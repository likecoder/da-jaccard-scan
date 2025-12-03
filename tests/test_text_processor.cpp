#include "text_processor.h"
#include <iostream>
#include <cassert>

using namespace text_processor;

void test_text_preprocessing() {
    std::cout << "测试文本预处理...";
    
    // 测试基本功能
    std::string test_text = "Hello, World! 123 This is a TEST.";
    std::string processed = preprocess_text(test_text);
    assert(processed == "hello world test");
    
    // 测试连续空格
    test_text = "   Multiple   spaces   here.   ";
    processed = preprocess_text(test_text);
    assert(processed == "multiple spaces here");
    
    // 测试特殊字符
    test_text = "Text with @#$%^&*() special chars!";
    processed = preprocess_text(test_text);
    assert(processed == "text special chars");
    
    // 测试停用词
    test_text = "The quick brown fox jumps over the lazy dog.";
    processed = preprocess_text(test_text);
    assert(processed == "quick brown fox jumps lazy dog");
    
    // 测试数字
    test_text = "123 456 789 numbers 0";
    processed = preprocess_text(test_text);
    assert(processed == "numbers");
    
    std::cout << "通过\n";
}

void test_stopwords() {
    std::cout << "测试停用词...";
    
    // 测试默认停用词
    std::string test_text = "the and of to a in for is on that";
    std::string processed = preprocess_text(test_text);
    assert(processed.empty());
    
    // 测试自定义停用词
    std::unordered_set<std::string> custom_stopwords = {"test", "custom", "stopwords"};
    set_stopwords(custom_stopwords);
    
    test_text = "test custom stopwords should be removed";
    processed = preprocess_text(test_text);
    assert(processed == "removed");
    
    // 恢复默认停用词
    set_stopwords({"the", "and", "of", "to", "a", "in", "for", "is", "on", "that"});
    
    std::cout << "通过\n";
}

int main(int argc, char* argv[]) {
    if (argc != 2 || std::string(argv[1]) != "text_processor") {
        std::cerr << "用法: test_jaccard_scan text_processor" << std::endl;
        return 1;
    }
    
    test_text_preprocessing();
    test_stopwords();
    
    std::cout << "所有文本预处理测试通过!" << std::endl;
    return 0;
}