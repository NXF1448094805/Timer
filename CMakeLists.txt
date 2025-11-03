# 指定 CMake 最低版本要求
cmake_minimum_required(VERSION 3.10)

# 项目名称和支持的语言（C/CXX）
project(cpp_test_project CXX)

# 设置 C++ 标准（例如 C++11/17/20）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 告诉 CMake 头文件所在目录
include_directories(include)

# 添加可执行文件（指定源文件）
add_executable(my_timer src/main.cpp)