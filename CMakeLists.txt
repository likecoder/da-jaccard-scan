cmake_minimum_required(VERSION 3.10)
project(jaccard-scan)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(jaccard-scan main.cpp)

# 链接必要的库（对于C++17的filesystem，可能需要链接stdc++fs）
if(MSVC)
    # Windows下不需要额外链接
else()
    target_link_libraries(jaccard-scan stdc++fs)
endif()

# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
