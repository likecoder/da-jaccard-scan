cmake_minimum_required(VERSION 3.10)

# 设置项目名称
project(JaccardScan)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(jaccard-scan 
    main.cpp 
    text_processor.cpp 
    shingler.cpp 
    jaccard_calculator.cpp 
    file_finder.cpp
)

# 链接必要的库
# 对于C++17的文件系统操作，需要链接stdc++fs（在某些编译器上）
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_link_libraries(jaccard-scan stdc++fs)
endif()
