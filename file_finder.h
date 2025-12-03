#ifndef FILE_FINDER_H
#define FILE_FINDER_H

#include <string>
#include <vector>

class FileFinder {
public:
    // 扫描指定文件夹内的所有文本文件（.txt, .text, .md等）
    std::vector<std::string> findTextFiles(const std::string& folderPath) const;
    
private:
    // 检查文件是否为文本文件（基于扩展名）
    bool isTextFile(const std::string& filename) const;
};

#endif // FILE_FINDER_H