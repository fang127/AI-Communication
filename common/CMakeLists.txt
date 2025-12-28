cmake_minimum_required(VERSION 3.15)

# 源文件
set(COMMON_SRC 
    src/logger.cpp
    src/metrics.cpp
)

# 创建静态库
add_library(AgentRpcCommon STATIC ${COMMON_SRC})

# 链接依赖
#target_link_libraries(AgentRpcCommon)

# 包含目录
target_include_directories(AgentRpcCommon PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 编译选项
target_compile_options(AgentRpcCommon PRIVATE -Wall -Wextra -std=c++17)