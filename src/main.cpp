#include "cli_parser.h"
#include "file_handler.h"
#include "similarity.h"
#include <iostream>
#include <vector>
#include <utility>
#include <algorithm>
#include <iomanip>

using namespace std;

int main(int argc, char* argv[]) {
    try {
        ProgramOptions options = CLIParser::parse(argc, argv);
        
        if (options.mode == ProgramOptions::Mode::HELP) {
            CLIParser::print_help();
            return 0;
        }
        
        if (options.verbose) {
            cout << "K-shingle 值设置为: " << options.k << endl;
        }
        
        // 生成源文件的Shingle
        if (options.verbose) {
            cout << "正在处理源文件: " << options.file1 << endl;
        }
        
        unordered_set<string> source_shingles = file_handler::generate_file_shingles(
            options.file1, options.k
        );
        
        if (options.verbose) {
            cout << "源文件生成了 " << source_shingles.size() << " 个Shingle" << endl;
        }
        
        if (options.mode == ProgramOptions::Mode::COMPARE_TWO_FILES) {
            // 比较两个文件
            if (options.verbose) {
                cout << "正在处理目标文件: " << options.file2 << endl;
            }
            
            unordered_set<string> target_shingles = file_handler::generate_file_shingles(
                options.file2, options.k
            );
            
            if (options.verbose) {
                cout << "目标文件生成了 " << target_shingles.size() << " 个Shingle" << endl;
            }
            
            double similarity = similarity::calculate_jaccard_similarity(
                source_shingles, target_shingles
            );
            
            cout << "文件相似度: " << fixed << setprecision(4) << (similarity * 100.0) << "%" << endl;
            
        } else if (options.mode == ProgramOptions::Mode::SCAN_DIRECTORY) {
            // 扫描目录
            if (options.verbose) {
                cout << "正在扫描目录: " << options.directory << endl;
            }
            
            vector<filesystem::path> text_files = file_handler::get_text_files_in_directory(
                options.directory
            );
            
            if (text_files.empty()) {
                cout << "目录中没有找到文本文件" << endl;
                return 0;
            }
            
            if (options.verbose) {
                cout << "找到 " << text_files.size() << " 个文本文件" << endl;
            }
            
            // 计算每个文件的相似度
            vector<pair<double, string>> results;
            results.reserve(text_files.size());
            
            for (const auto& file_path : text_files) {
                // 跳过源文件本身
                if (filesystem::equivalent(file_path, options.file1)) {
                    continue;
                }
                
                try {
                    if (options.verbose) {
                        cout << "正在处理: " << file_path.filename() << endl;
                    }
                    
                    unordered_set<string> target_shingles = file_handler::generate_file_shingles(
                        file_path.string(), options.k
                    );
                    
                    double similarity = similarity::calculate_jaccard_similarity(
                        source_shingles, target_shingles
                    );
                    
                    results.emplace_back(similarity, file_path.string());
                    
                } catch (const exception& e) {
                    cerr << "处理文件失败 " << file_path << ": " << e.what() << endl;
                }
            }
            
            // 按相似度从高到低排序
            sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
                return a.first > b.first;
            });
            
            // 输出结果
            cout << "\n相似度排名:\n";
            cout << "==========================================\n";
            cout << setw(6) << "相似度" << "  文件路径" << endl;
            cout << "==========================================\n";
            
            for (const auto& [similarity, file_path] : results) {
                cout << fixed << setprecision(2) << (similarity * 100.0) << "%";
                cout << "  " << file_path << endl;
            }
            
            cout << "==========================================\n";
        }
        
        return 0;
        
    } catch (const exception& e) {
        cerr << "错误: " << e.what() << endl;
        return 1;
    }
}