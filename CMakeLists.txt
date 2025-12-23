cmake_minimum_required(VERSION 3.15)

project(AgentCommunication VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

# 包含公共头文件目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/common/include)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O0 -g")

# 添加公共模块子目录
add_subdirectory(common)