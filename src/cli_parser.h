#pragma once

#include <string>
#include <vector>
#include <optional>

struct ProgramOptions {
    enum class Mode {
        COMPARE_TWO_FILES,
        SCAN_DIRECTORY,
        HELP
    };
    
    Mode mode = Mode::HELP;
    std::string file1;
    std::string file2;
    std::string directory;
    int k = 3; // 默认K值为3
    bool verbose = false;
};

class CLIParser {
public:
    // 解析命令行参数
    static ProgramOptions parse(int argc, char* argv[]);
    
    // 打印帮助信息
    static void print_help();
    
    // 打印版本信息
    static void print_version();
    
private:
    // 检查文件是否存在
    static bool file_exists(const std::string& file_path);
    
    // 检查目录是否存在
    static bool directory_exists(const std::string& directory_path);
};
