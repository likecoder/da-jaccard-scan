cmake_minimum_required(VERSION 3.16)

# 添加测试可执行文件
add_executable(test_jaccard_scan
    test_text_processor.cpp
    test_shingling.cpp
    test_similarity.cpp
    test_file_handler.cpp
    test_cli_parser.cpp
)

# 包含头文件目录
target_include_directories(test_jaccard_scan
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

# 链接必要的库
target_link_libraries(test_jaccard_scan
    PRIVATE
        stdc++fs
)

# 添加测试
add_test(NAME test_text_processor COMMAND test_jaccard_scan text_processor)
add_test(NAME test_shingling COMMAND test_jaccard_scan shingling)
add_test(NAME test_similarity COMMAND test_jaccard_scan similarity)
add_test(NAME test_file_handler COMMAND test_jaccard_scan file_handler)
add_test(NAME test_cli_parser COMMAND test_jaccard_scan cli_parser)

# 设置编译选项
if(MSVC)
    target_compile_options(test_jaccard_scan PRIVATE /W4 /WX)
else()
    target_compile_options(test_jaccard_scan PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()