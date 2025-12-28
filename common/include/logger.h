/*
 * @Author: harry
 * @Date: 2025-12-21 21:59:04
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-29 00:16:25
 * @Description:
 * @FilePath: /AI-Communication/common/include/logger.h
 */
#pragma once

#include <chrono>
#include <coroutine>
#include <map>
#include <string>
#include <thread>

namespace AgentRPC
{
namespace Common
{

/**
 * @brief 日志级别
 */
enum class LogLevel
{
    TRACE = 0,
    DEBUG = 1,
    INFO = 2,
    WARN = 3,
    ERROR = 4,
    FATAL = 5,
};

/**
 * @brief 日志配置
 */
struct LogConfig
{
    LogLevel level = LogLevel::INFO;                                    // 默认日志级别
    std::string logFile = "";                                           // 日志文件路径，空表示不写文件
    bool consoleOutPut = true;                                          // 是否输出到控制台
    bool asyncLogging = true;                                           // 是否异步日志
    size_t maxFileSize = 100 * 1024 * 1024;                             // 日志文件最大大小，默认10MB
    int maxFiles = 10;                                                  // 最大日志文件数量，默认10个
    std::string format = "[%Y-%m-%d %H:%M:%S.%f] [%l] [%t] [%s:%n] %v"; // 日志格式
    bool colorOutput = true;                                            // 是否启用彩色输出
};

/**
 * @brief 日志条目
 */
struct LogEntry
{
    LogLevel level;                                  // 日志级别
    std::string message;                             // 日志消息
    std::string file;                                // 源文件名
    int line;                                        // 行号
    std::string function;                            // 函数名
    std::thread::id threadId;                        // 线程ID
    std::chrono::system_clock::time_point timestamp; // 时间戳
    std::map<std::string, std::string> fields;       // 额外字段
};

/**
 * @brief 日志器接口
 */
class Logger
{
public:
    /**
     * @brief 虚析构函数
     */
    virtual ~Logger() = default;

    /**
     * @param[in] message 日志消息
     * @param[in] file 源文件名
     * @param[in] line 行号
     * @param[in] function 函数名
     * @brief 记录TRACE级别日志
     */
    virtual void trace(const std::string &message,
                       const std::string &file = "",
                       int line = 0,
                       const std::string &function = "") = 0;

    /**
     * @param[in] message 日志消息
     * @param[in] file 源文件名
     * @param[in] line 行号
     * @param[in] function 函数名
     * @brief 记录DEBUG级别日志
     */
    virtual void debug(const std::string &message,
                       const std::string &file = "",
                       int line = 0,
                       const std::string &function = "") = 0;

    /**
     * @param[in] message 日志消息
     * @param[in] file 源文件名
     * @param[in] line 行号
     * @param[in] function 函数名
     * @brief 记录INFO级别日志
     */
    virtual void info(const std::string &message,
                      const std::string &file = "",
                      int line = 0,
                      const std::string &function = "") = 0;

    /**
     * @param[in] message 日志消息
     * @param[in] file 源文件名
     * @param[in] line 行号
     * @param[in] function 函数名
     * @brief 记录WARN级别日志
     */
    virtual void warn(const std::string &message,
                      const std::string &file = "",
                      int line = 0,
                      const std::string &function = "") = 0;

    /**
     * @param[in] message 日志消息
     * @param[in] file 源文件名
     * @param[in] line 行号
     * @param[in] function 函数名
     * @brief 记录ERROR级别日志
     */
    virtual void error(const std::string &message,
                       const std::string &file = "",
                       int line = 0,
                       const std::string &function = "") = 0;

    /**
     * @param[in] message 日志消息
     * @param[in] file 源文件名
     * @param[in] line 行号
     * @param[in] function 函数名
     * @brief 记录FATAL级别日志
     */
    virtual void fatal(const std::string &message,
                       const std::string &file = "",
                       int line = 0,
                       const std::string &function = "") = 0;

    /**
     * @brief 刷新日志缓冲区
     */
    virtual void flush() = 0;
};

/**
 * @param[in] message 日志消息
 * @brief 记录TRACE级别日志
 * @note 该函数为全局日志记录函数，实际实现应调用具体的Logger实例
 */
void logTrace(const std::string &message);

/**
 * @param[in] message 日志消息
 * @brief 记录DEBUG级别日志
 * @note 该函数为全局日志记录函数，实际实现应调用具体的Logger实例
 */
void logDebug(const std::string &message);

/**
 * @param[in] message 日志消息
 * @brief 记录INFO级别日志
 * @note 该函数为全局日志记录函数，实际实现应调用具体的Logger实例
 */
void logInfo(const std::string &message);

/**
 * @param[in] message 日志消息
 * @brief 记录WARN级别日志
 * @note 该函数为全局日志记录函数，实际实现应调用具体的Logger实例
 */
void logWarn(const std::string &message);

/**
 * @param[in] message 日志消息
 * @brief 记录ERROR级别日志
 * @note 该函数为全局日志记录函数，实际实现应调用具体的Logger实例
 */
void logError(const std::string &message);

/**
 * @param[in] message 日志消息
 * @brief 记录FATAL级别日志
 * @note 该函数为全局日志记录函数，实际实现应调用具体的Logger实例
 */
void logFatal(const std::string &message);

// 便利宏 - 直接调用全局函数
#define LOG_TRACE(msg) AgentRPC::Common::logTrace(msg)
#define LOG_DEBUG(msg) AgentRPC::Common::logDebug(msg)
#define LOG_INFO(msg) AgentRPC::Common::logInfo(msg)
#define LOG_WARN(msg) AgentRPC::Common::logWarn(msg)
#define LOG_ERROR(msg) AgentRPC::Common::logError(msg)
#define LOG_FATAL(msg) AgentRPC::Common::logFatal(msg)

} // namespace Common
} // namespace AgentRPC