#pragma once

#include <string>
#include <vector>
#include <unordered_set>
#include <filesystem>

namespace file_handler {
    // 读取文件内容
    std::string read_file(const std::string& file_path);
    
    // 获取文件夹中的所有文本文件
    std::vector<std::filesystem::path> get_text_files_in_directory(const std::string& directory_path);
    
    // 检查文件是否为文本文件
    bool is_text_file(const std::filesystem::path& file_path);
    
    // 生成文件的Shingle特征集合
    std::unordered_set<std::string> generate_file_shingles(
        const std::string& file_path,
        int k
    );
}