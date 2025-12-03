#include "file_handler.h"
#include "text_processor.h"
#include "shingling.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

std::string file_handler::read_file(const std::string& file_path) {
    std::ifstream file(file_path);
    
    if (!file.is_open()) {
        throw std::runtime_error("无法打开文件: " + file_path);
    }
    
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    
    return buffer.str();
}

bool file_handler::is_text_file(const std::filesystem::path& file_path) {
    std::string extension = file_path.extension().string();
    
    // 常见的文本文件扩展名
    const std::vector<std::string> text_extensions = {
        ".txt", ".text", ".md", ".rst", ".html", ".htm", ".xml",
        ".cpp", ".h", ".hpp", ".c", ".java", ".py", ".js", ".jsx",
        ".ts", ".tsx", ".go", ".rs", ".php", ".rb", ".sh", ".bat",
        ".css", ".scss", ".json", ".yaml", ".yml", ".ini", ".cfg",
        ".conf", ".log", ".csv", ".sql", ".tex", ".rtf"
    };
    
    // 转换为小写
    std::transform(extension.begin(), extension.end(), extension.begin(), ::tolower);
    
    return std::find(text_extensions.begin(), text_extensions.end(), extension) != text_extensions.end();
}

std::vector<std::filesystem::path> file_handler::get_text_files_in_directory(const std::string& directory_path) {
    std::vector<std::filesystem::path> text_files;
    
    if (!std::filesystem::exists(directory_path) || !std::filesystem::is_directory(directory_path)) {
        throw std::runtime_error("目录不存在或不是目录: " + directory_path);
    }
    
    for (const auto& entry : std::filesystem::directory_iterator(directory_path)) {
        if (entry.is_regular_file() && is_text_file(entry.path())) {
            text_files.push_back(entry.path());
        }
    }
    
    return text_files;
}

std::unordered_set<std::string> file_handler::generate_file_shingles(
    const std::string& file_path,
    int k
) {
    std::string raw_text = read_file(file_path);
    std::string processed_text = text_processor::preprocess_text(raw_text);
    return shingling::generate_shingles(processed_text, k);
}