/*
 * @Author: harry
 * @Date: 2025-12-22 21:48:28
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-29 00:16:31
 * @Description: 跨模块共享的配置、服务端点、线程安全队列、回调签名
 * @FilePath: /AI-Communication/common/include/types.h
 */
#pragma once

#include <chrono>
#include <condition_variable>
#include <functional>
#include <map>
#include <mutex>
#include <queue>
#include <string>

namespace AgentRPC
{
namespace Common
{

/**
 * @brief RPC 配置结构体
 */
struct RPCConfig
{
    // RPC Server 配置
    std::string serverAddress;                      // 服务器地址
    int maxMessageSize = 4 * 1024 * 1024;           // 最大消息大小, 默认 4MB
    int maxReceiveMessageSize = 4 * 1024 * 1024;    // 最大接收消息大小，默认 4MB
    int timeoutSeconds = 30;                        // 超时时间，默认 30 秒
    int maxRetries = 3;                             // 最大重试次数，默认 3 次
    int heartbeatIntervalSeconds = 30;              // 心跳间隔时间，默认 30 秒
    bool enableSSL = false;                         // 是否启用 SSL，默认不启用
    std::string sslCertPath;                        // SSL 证书路径
    std::string sslKeyPath;                         // SSL 密钥路径
    std::string logLevel = "INFO";                  // 日志级别，默认 INFO
    std::string registryAddress = "localhost:8500"; // 服务注册中心地址

    // A2A 配置
    std::string orchestratorURL = "http://localhost:5000";  // 编排器 URL
    int orchestratorPort = 5000;                            // 编排器端口
    std::string agentRegistryURL = "http://localhost:8500"; // Agent 注册中心 URL
    bool enableA2A = true;                                  // 是否启用 A2A 通信，默认启用
    bool enableRedisTaskStore = false;                      // 是否启用 Redis 作为任务存储，默认不启用
    std::string redisURL = "localhost:6379";                // Redis 服务器 URL
    int a2aTimeoutSeconds = 30;                             // A2A 超时时间，默认 30 秒
    int a2aHistoryLength = 10;                              // A2A 历史记录长度，默认 10 条
};

/**
 * @brief 服务信息
 */
struct ServiceEndpoint
{
    std::string host;                                    // 服务主机地址
    int port;                                            // 服务端口号
    std::string serviceName;                             // 服务名称
    std::string version;                                 // 服务版本
    std::map<std::string, std::string> metadata;         // 其他元数据
    bool isHealthy;                                      // 服务健康状态
    std::chrono::steady_clock::time_point lastHeartbeat; // 上次心跳时间
};

/**
 * @brief 线程安全消息队列模板类
 */
template <typename T>
class MessageQueue
{
public:
    /**
     * @param item 消息
     * @brief 将消息推入队列
     */
    void push(const T &item)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(item);
        cond_.notify_one();
    }

    /**
     * @param item 消息
     * @param timeout 超时时间
     * @return 是否成功弹出消息
     * @brief 从队列中弹出消息，支持超时
     */
    bool try_pop(T &item, std::chrono::milliseconds timeout = std::chrono::microseconds(0))
    {
        std::unique_lock<std::mutex> lock(mutex_);
        // 等待直到队列非空或超时
        if (cond_.wait_for(lock, timeout, [this] { return !queue_.empty(); }))
        {
            item = queue_.front();
            queue_.pop();
            return true;
        }
        return false; // 超时或队列为空
    }

    /**
     * @brief 获取队列大小
     * @return 队列大小
     */
    size_t size() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }

    /**
     * @brief 检查队列是否为空
     * @return 队列是否为空
     */
    bool empty() const
    {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

private:
    mutable std::mutex mutex_;     // 互斥锁
    std::queue<T> queue_;          // 消息队列
    std::condition_variable cond_; // 条件变量
};

// 回调函数类型定义
typedef std::function<void(const std::string &)> MessageHandler;
typedef std::function<void(std::string &, int)> ErrorHandler;
typedef std::function<bool()> HealthCheckHandler;

} // namespace Common
} // namespace AgentRPC