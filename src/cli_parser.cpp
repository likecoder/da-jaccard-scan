#include "cli_parser.h"
#include <iostream>
#include <filesystem>
#include <algorithm>
#include <cstring>

using namespace std;

bool CLIParser::file_exists(const string& file_path) {
    return filesystem::exists(file_path) && filesystem::is_regular_file(file_path);
}

bool CLIParser::directory_exists(const string& directory_path) {
    return filesystem::exists(directory_path) && filesystem::is_directory(directory_path);
}

ProgramOptions CLIParser::parse(int argc, char* argv[]) {
    ProgramOptions options;
    vector<string> args(argv + 1, argv + argc);
    
    if (args.empty()) {
        options.mode = ProgramOptions::Mode::HELP;
        return options;
    }
    
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "--help" || args[i] == "-h") {
            options.mode = ProgramOptions::Mode::HELP;
            return options;
        } else if (args[i] == "--version" || args[i] == "-v") {
            print_version();
            exit(0);
        } else if (args[i] == "--k" || args[i] == "-k") {
            if (i + 1 < args.size()) {
                try {
                    options.k = stoi(args[i + 1]);
                    if (options.k <= 0) {
                        cerr << "错误: K值必须大于0" << endl;
                        options.mode = ProgramOptions::Mode::HELP;
                        return options;
                    }
                    i++;
                } catch (...) {
                    cerr << "错误: 无效的K值" << endl;
                    options.mode = ProgramOptions::Mode::HELP;
                    return options;
                }
            } else {
                cerr << "错误: --k 参数需要一个值" << endl;
                options.mode = ProgramOptions::Mode::HELP;
                return options;
            }
        } else if (args[i] == "--verbose" || args[i] == "-V") {
            options.verbose = true;
        } else if (args[i] == "compare" || args[i] == "c") {
            if (i + 2 < args.size()) {
                options.mode = ProgramOptions::Mode::COMPARE_TWO_FILES;
                options.file1 = args[i + 1];
                options.file2 = args[i + 2];
                
                if (!file_exists(options.file1)) {
                    cerr << "错误: 文件不存在: " << options.file1 << endl;
                    options.mode = ProgramOptions::Mode::HELP;
                    return options;
                }
                
                if (!file_exists(options.file2)) {
                    cerr << "错误: 文件不存在: " << options.file2 << endl;
                    options.mode = ProgramOptions::Mode::HELP;
                    return options;
                }
                
                i += 2;
            } else {
                cerr << "错误: compare 命令需要两个文件参数" << endl;
                options.mode = ProgramOptions::Mode::HELP;
                return options;
            }
        } else if (args[i] == "scan" || args[i] == "s") {
            if (i + 2 < args.size()) {
                options.mode = ProgramOptions::Mode::SCAN_DIRECTORY;
                options.file1 = args[i + 1];
                options.directory = args[i + 2];
                
                if (!file_exists(options.file1)) {
                    cerr << "错误: 文件不存在: " << options.file1 << endl;
                    options.mode = ProgramOptions::Mode::HELP;
                    return options;
                }
                
                if (!directory_exists(options.directory)) {
                    cerr << "错误: 目录不存在: " << options.directory << endl;
                    options.mode = ProgramOptions::Mode::HELP;
                    return options;
                }
                
                i += 2;
            } else {
                cerr << "错误: scan 命令需要一个源文件和一个目录参数" << endl;
                options.mode = ProgramOptions::Mode::HELP;
                return options;
            }
        } else {
            cerr << "错误: 未知参数: " << args[i] << endl;
            options.mode = ProgramOptions::Mode::HELP;
            return options;
        }
    }
    
    return options;
}

void CLIParser::print_help() {
    cout << "文本查重与相似度计算工具 (基于Jaccard系数)\n";
    cout << "\n";
    cout << "用法:\n";
    cout << "  jaccard-scan [选项] <命令> [参数]\n";
    cout << "\n";
    cout << "命令:\n";
    cout << "  compare | c <文件1> <文件2>    比较两个文件的相似度\n";
    cout << "  scan | s <源文件> <目录>      扫描目录中的所有文本文件与源文件的相似度\n";
    cout << "\n";
    cout << "选项:\n";
    cout << "  --k | -k <值>                 设置K-shingle的K值 (默认: 3)\n";
    cout << "  --verbose | -V                显示详细信息\n";
    cout << "  --help | -h                   显示此帮助信息\n";
    cout << "  --version | -v                显示版本信息\n";
    cout << "\n";
    cout << "示例:\n";
    cout << "  jaccard-scan compare file1.txt file2.txt\n";
    cout << "  jaccard-scan scan source.txt documents/\n";
    cout << "  jaccard-scan -k 2 compare file1.txt file2.txt\n";
    cout << "\n";
    cout << "说明:\n";
    cout << "  - 工具使用K-shingle技术提取文本特征\n";
    cout << "  - 基于Jaccard相似系数计算相似度 (0.0 - 1.0)\n";
    cout << "  - 自动进行文本预处理: 小写转换、去标点、去数字、去停用词\n";
    cout << "  - 支持常见的文本文件格式 (.txt, .md, .cpp, .py 等)\n";
    cout << endl;
}

void CLIParser::print_version() {
    cout << "jaccard-scan v1.0.0\n";
    cout << "基于Jaccard相似系数的文本查重工具\n";
    cout << "Copyright (c) 2024\n";
    cout << endl;
}