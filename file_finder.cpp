#include "file_finder.h"
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

std::vector<std::string> FileFinder::findTextFiles(const std::string& folderPath) const {
    std::vector<std::string> textFiles;
    
    if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
        throw std::runtime_error("指定路径不存在或不是文件夹: " + folderPath);
    }
    
    // 遍历文件夹内的所有文件
    for (const auto& entry : fs::directory_iterator(folderPath)) {
        if (entry.is_regular_file()) {
            std::string filename = entry.path().string();
            if (isTextFile(filename)) {
                textFiles.push_back(filename);
            }
        }
    }
    
    return textFiles;
}

bool FileFinder::isTextFile(const std::string& filename) const {
    // 支持的文本文件扩展名列表
    const std::vector<std::string> textExtensions = {
        ".txt", ".text", ".md", ".markdown", ".cpp", ".h", ".c", ".hpp",
        ".java", ".py", ".js", ".html", ".css", ".xml", ".json"
    };
    
    // 将文件名转换为小写，以便不区分大小写的比较
    std::string lowercaseFilename = filename;
    std::transform(lowercaseFilename.begin(), lowercaseFilename.end(), lowercaseFilename.begin(), ::tolower);
    
    // 检查文件名是否以任何一个文本扩展名结尾
    for (const std::string& extension : textExtensions) {
        if (lowercaseFilename.size() >= extension.size()) {
            if (lowercaseFilename.substr(lowercaseFilename.size() - extension.size()) == extension) {
                return true;
            }
        }
    }
    
    return false;
}
