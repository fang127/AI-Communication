# AI Orchestrator Example
# 基于 a2a-cpp/examples/multi_agent_demo 的集成示例

cmake_minimum_required(VERSION 3.15)

# Orchestrator 可执行文件
add_executable(ai_orchestrator
    orchestrator_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/src/examples/redis_task_store.cpp
)

target_include_directories(ai_orchestrator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include/a2a/examples
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a_adapter/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../orchestrator/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mcp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../common/include
    ${CMAKE_BINARY_DIR}/proto
)

target_link_libraries(ai_orchestrator
    a2a
    a2a_adapter
    orchestrator
    agent_rpc_mcp
    proto_lib
    ${AGENT_RPC_GRPC_TARGET}
    ${AGENT_RPC_PROTOBUF_TARGET}
    ${AGENT_RPC_CURL_TARGET}
    ${AGENT_RPC_THREADS_TARGET}
    ${AGENT_RPC_HIREDIS_TARGET}
)

# Math Agent 可执行文件
add_executable(ai_math_agent
    math_agent_main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/src/examples/redis_task_store.cpp
)

target_include_directories(ai_math_agent PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include/a2a/examples
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/../../mcp/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../common/include
    ${CMAKE_BINARY_DIR}/proto
)

target_link_libraries(ai_math_agent
    a2a
    agent_rpc_mcp
    proto_lib
    ${AGENT_RPC_GRPC_TARGET}
    ${AGENT_RPC_PROTOBUF_TARGET}
    ${AGENT_RPC_CURL_TARGET}
    ${AGENT_RPC_THREADS_TARGET}
    ${AGENT_RPC_HIREDIS_TARGET}
)

# Registry Server 可执行文件
add_executable(ai_registry_server
    registry_server_main.cpp
)

target_include_directories(ai_registry_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include/a2a/examples
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/third_party
)

target_link_libraries(ai_registry_server
    a2a
    ${AGENT_RPC_CURL_TARGET}
    ${AGENT_RPC_THREADS_TARGET}
)

# Interactive Client 可执行文件
add_executable(ai_client
    client_main.cpp
)

target_include_directories(ai_client PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/include/a2a/examples
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a/third_party
    ${CMAKE_CURRENT_SOURCE_DIR}/../../a2a_adapter/include
    ${CMAKE_BINARY_DIR}/proto
)

target_link_libraries(ai_client
    a2a
    a2a_adapter
    proto_lib
    ${AGENT_RPC_GRPC_TARGET}
    ${AGENT_RPC_PROTOBUF_TARGET}
    ${AGENT_RPC_CURL_TARGET}
    ${AGENT_RPC_THREADS_TARGET}
)
