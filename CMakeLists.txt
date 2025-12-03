cmake_minimum_required(VERSION 3.16)
project(jaccard-scan VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 添加可执行文件
add_executable(jaccard-scan
    src/main.cpp
    src/text_processor.cpp
    src/shingling.cpp
    src/similarity.cpp
    src/file_handler.cpp
    src/cli_parser.cpp
)

# 包含头文件目录
target_include_directories(jaccard-scan
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

# 链接必要的库
target_link_libraries(jaccard-scan
    PRIVATE
        stdc++fs
)

# 设置编译选项
if(MSVC)
    target_compile_options(jaccard-scan PRIVATE /W4 /WX)
else()
    target_compile_options(jaccard-scan PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

# 安装目标
install(TARGETS jaccard-scan
    RUNTIME DESTINATION bin
)

# 添加测试
enable_testing()
add_subdirectory(tests)