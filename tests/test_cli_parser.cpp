#include "cli_parser.h"
#include <iostream>
#include <cassert>
#include <vector>
#include <string>

using namespace std;

void test_parse_compare_mode() {
    cout << "测试比较模式参数解析...";
    
    // 创建临时测试文件
    ofstream out1("test1.txt");
    out1 << "Test";
    out1.close();
    
    ofstream out2("test2.txt");
    out2 << "Test";
    out2.close();
    
    // 测试基本比较命令
    char* argv1[] = {"jaccard-scan", "compare", "test1.txt", "test2.txt"};
    int argc1 = sizeof(argv1) / sizeof(argv1[0]);
    ProgramOptions options1 = CLIParser::parse(argc1, argv1);
    assert(options1.mode == ProgramOptions::Mode::COMPARE_TWO_FILES);
    assert(options1.file1 == "test1.txt");
    assert(options1.file2 == "test2.txt");
    assert(options1.k == 3);
    
    // 测试带K值的比较命令
    char* argv2[] = {"jaccard-scan", "-k", "2", "compare", "test1.txt", "test2.txt"};
    int argc2 = sizeof(argv2) / sizeof(argv2[0]);
    ProgramOptions options2 = CLIParser::parse(argc2, argv2);
    assert(options2.mode == ProgramOptions::Mode::COMPARE_TWO_FILES);
    assert(options2.k == 2);
    
    // 测试verbose模式
    char* argv3[] = {"jaccard-scan", "-V", "compare", "test1.txt", "test2.txt"};
    int argc3 = sizeof(argv3) / sizeof(argv3[0]);
    ProgramOptions options3 = CLIParser::parse(argc3, argv3);
    assert(options3.verbose == true);
    
    // 清理
    filesystem::remove("test1.txt");
    filesystem::remove("test2.txt");
    
    cout << "通过\n";
}

void test_parse_scan_mode() {
    cout << "测试扫描模式参数解析...";
    
    // 创建临时测试文件和目录
    ofstream out("test_source.txt");
    out << "Test";
    out.close();
    
    filesystem::create_directory("test_scan_dir");
    
    // 测试基本扫描命令
    char* argv1[] = {"jaccard-scan", "scan", "test_source.txt", "test_scan_dir"};
    int argc1 = sizeof(argv1) / sizeof(argv1[0]);
    ProgramOptions options1 = CLIParser::parse(argc1, argv1);
    assert(options1.mode == ProgramOptions::Mode::SCAN_DIRECTORY);
    assert(options1.file1 == "test_source.txt");
    assert(options1.directory == "test_scan_dir");
    
    // 测试带K值的扫描命令
    char* argv2[] = {"jaccard-scan", "scan", "test_source.txt", "test_scan_dir", "-k", "4"};
    int argc2 = sizeof(argv2) / sizeof(argv2[0]);
    ProgramOptions options2 = CLIParser::parse(argc2, argv2);
    assert(options2.k == 4);
    
    // 清理
    filesystem::remove("test_source.txt");
    filesystem::remove_all("test_scan_dir");
    
    cout << "通过\n";
}

void test_parse_help_mode() {
    cout << "测试帮助模式参数解析...";
    
    // 测试帮助命令
    char* argv1[] = {"jaccard-scan", "--help"};
    int argc1 = sizeof(argv1) / sizeof(argv1[0]);
    ProgramOptions options1 = CLIParser::parse(argc1, argv1);
    assert(options1.mode == ProgramOptions::Mode::HELP);
    
    // 测试空参数
    char* argv2[] = {"jaccard-scan"};
    int argc2 = sizeof(argv2) / sizeof(argv2[0]);
    ProgramOptions options2 = CLIParser::parse(argc2, argv2);
    assert(options2.mode == ProgramOptions::Mode::HELP);
    
    // 测试未知参数
    char* argv3[] = {"jaccard-scan", "unknown"};
    int argc3 = sizeof(argv3) / sizeof(argv3[0]);
    ProgramOptions options3 = CLIParser::parse(argc3, argv3);
    assert(options3.mode == ProgramOptions::Mode::HELP);
    
    // 测试不完整的命令
    char* argv4[] = {"jaccard-scan", "compare", "file1.txt"};
    int argc4 = sizeof(argv4) / sizeof(argv4[0]);
    ProgramOptions options4 = CLIParser::parse(argc4, argv4);
    assert(options4.mode == ProgramOptions::Mode::HELP);
    
    cout << "通过\n";
}

int main(int argc, char* argv[]) {
    if (argc != 2 || string(argv[1]) != "cli_parser") {
        cerr << "用法: test_jaccard_scan cli_parser" << endl;
        return 1;
    }
    
    test_parse_compare_mode();
    test_parse_scan_mode();
    test_parse_help_mode();
    
    cout << "所有命令行解析测试通过!" << endl;
    return 0;
}