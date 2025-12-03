#include "file_handler.h"
#include <iostream>
#include <cassert>
#include <filesystem>
#include <fstream>

using namespace file_handler;

void test_is_text_file() {
    std::cout << "测试文本文件检测...";
    
    assert(is_text_file("test.txt"));
    assert(is_text_file("test.md"));
    assert(is_text_file("test.cpp"));
    assert(is_text_file("test.py"));
    assert(is_text_file("test.html"));
    
    assert(!is_text_file("test.exe"));
    assert(!is_text_file("test.jpg"));
    assert(!is_text_file("test.png"));
    assert(!is_text_file("test.zip"));
    assert(!is_text_file("test.pdf"));
    
    std::cout << "通过\n";
}

void test_read_file() {
    std::cout << "测试文件读取...";
    
    // 创建临时测试文件
    std::string test_file = "test_read_file.txt";
    std::ofstream out(test_file);
    out << "Hello, World! This is a test file.";
    out.close();
    
    std::string content = read_file(test_file);
    assert(content == "Hello, World! This is a test file.");
    
    // 删除临时文件
    std::filesystem::remove(test_file);
    
    std::cout << "通过\n";
}

void test_get_text_files_in_directory() {
    std::cout << "测试目录文本文件获取...";
    
    // 创建临时测试目录
    std::string test_dir = "test_dir";
    std::filesystem::create_directory(test_dir);
    
    // 创建测试文件
    std::ofstream out1(test_dir + "/file1.txt");
    out1 << "Test file 1";
    out1.close();
    
    std::ofstream out2(test_dir + "/file2.md");
    out2 << "Test file 2";
    out2.close();
    
    std::ofstream out3(test_dir + "/file3.exe");
    out3 << "Test file 3";
    out3.close();
    
    // 获取文本文件
    std::vector<std::filesystem::path> text_files = get_text_files_in_directory(test_dir);
    
    // 应该找到2个文本文件
    assert(text_files.size() == 2);
    
    // 清理
    std::filesystem::remove_all(test_dir);
    
    std::cout << "通过\n";
}

int main(int argc, char* argv[]) {
    if (argc != 2 || std::string(argv[1]) != "file_handler") {
        std::cerr << "用法: test_jaccard_scan file_handler" << std::endl;
        return 1;
    }
    
    test_is_text_file();
    test_read_file();
    test_get_text_files_in_directory();
    
    std::cout << "所有文件处理测试通过!" << std::endl;
    return 0;
}