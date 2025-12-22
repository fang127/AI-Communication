/*
 * @Author: harry
 * @Date: 2025-12-21 22:21:23
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-22 00:30:29
 * @Description: logger implementation
 * @FilePath: /AI-Middle-Platform/common/src/logger.cpp
 */

#include "common/include/logger.h"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>

namespace AgentRPC
{
namespace Common
{
/**
 * @brief 简单的日志记录器实现
 * @details 为什么声明在 cpp 文件中？
 * 1. 隐藏实现细节：将类的实现放在 cpp
 * 文件中，可以隐藏类的具体实现细节，只暴露接口，增强封装性。
 * 2.
 * 减少编译依赖：如果类的实现放在头文件中，任何对头文件的修改都会导致所有包含该头文件的源文件重新编译。将实现放在
 * cpp 文件中，可以减少这种编译依赖，提高编译效率。
 * 3.
 * 控制符号导出：在某些情况下，可能希望控制哪些符号被导出到共享库中。将实现放在
 * cpp 文件中，可以更好地控制符号的可见性。
 */
class SimpleLogger : public Logger
{
public:
    SimpleLogger()
        : logLevel_(LogLevel::INFO), consoleOutput_(true), logFilePath_(""),
          fileOutput_(false) {};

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
                       const std::string &function = "") override
    {
        log(LogLevel::TRACE, message, file, line, function);
    }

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
                       const std::string &function = "") override
    {
        log(LogLevel::DEBUG, message, file, line, function);
    }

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
                      const std::string &function = "") override
    {
        log(LogLevel::INFO, message, file, line, function);
    }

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
                      const std::string &function = "") override
    {
        log(LogLevel::WARN, message, file, line, function);
    }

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
                       const std::string &function = "") override
    {
        log(LogLevel::ERROR, message, file, line, function);
    }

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
                       const std::string &function = "") override
    {
        log(LogLevel::FATAL, message, file, line, function);
    }

    /**
     * @brief 刷新日志缓冲区
     */
    virtual void flush() override { std::cout.flush(); }

    /**
     * @param[in] level 日志级别
     * @brief 设置日志级别
     */
    void setLogLevel(LogLevel level)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        logLevel_ = level;
    }

    /**
     * @param[in] filePath 日志文件路径
     * @brief 设置日志文件路径
     */
    void setLogFile(const std::string &filePath)
    {
        std::lock_guard<std::mutex> lock(mutex_);
        logFilePath_ = filePath;
        fileOutput_ = !filePath.empty();
    }

private:
    void log(LogLevel level,
             const std::string &message,
             const std::string &file = "",
             int line = 0,
             const std::string &function = "")
    {
        // 检查日志级别
        if (level < logLevel_)
        {
            return;
        }

        std::lock_guard<std::mutex> lock(mutex_);

        // 获取当前时间戳
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                      now.time_since_epoch()) %
                  1000;

        // 格式化时间
        std::stringstream ss;
        ss << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S");
        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();

        // 获取日志级别字符串
        std::string levelStr;
        switch (level)
        {
            case LogLevel::TRACE:
                levelStr = "TRACE";
                break;
            case LogLevel::DEBUG:
                levelStr = "DEBUG";
                break;
            case LogLevel::INFO:
                levelStr = "INFO";
                break;
            case LogLevel::WARN:
                levelStr = "WARN";
                break;
            case LogLevel::ERROR:
                levelStr = "ERROR";
                break;
            case LogLevel::FATAL:
                levelStr = "FATAL";
                break;
            default:
                levelStr = "UNKNOWN";
                break;
        }

        // 构建日志消息
        // 打印出来类似：[2025-12-21 22:21:23.123] [INFO] This is a log message.
        std::string logMessage =
            "[" + ss.str() + "] [" + levelStr + "] " + message;
        if (!file.empty())
        {
            logMessage += " [" + file;
            if (line > 0)
            {
                logMessage += ":" + std::to_string(line);
            }
            if (!function.empty())
            {
                logMessage += " " + function;
            }
            logMessage += "]";
        }

        // 输出到控制台
        if (consoleOutput_)
        {
            std::cout << logMessage << std::endl;
        }

        // 输出到文件
        if (fileOutput_)
        {
            std::ofstream fileStream(logFilePath_, std::ios::app);
            if (fileStream.is_open())
            {
                fileStream << logMessage << std::endl;
                fileStream.close();
            }
        }
    }

    LogLevel logLevel_;       // 当前日志级别
    bool consoleOutput_;      // 是否输出到控制台
    std::string logFilePath_; // 日志文件路径
    bool fileOutput_;         // 是否输出到文件
    std::mutex mutex_;        // 互斥锁，确保线程安全
};

static SimpleLogger loggerInstance; // 全局日志记录器实例

/**
 * @param[in] message 日志消息
 * @brief 便利函数，记录TRACE级别日志
 */
void logTrace(const std::string &message) { loggerInstance.trace(message); }

/**
 * @param[in] message 日志消息
 * @brief 便利函数，记录DEBUG级别日志
 */
void logDebug(const std::string &message) { loggerInstance.debug(message); }

/**
 * @param[in] message 日志消息
 * @brief 便利函数，记录INFO级别日志
 */
void logInfo(const std::string &message) { loggerInstance.info(message); }

/**
 * @param[in] message 日志消息
 * @brief 便利函数，记录WARN级别日志
 */
void logWarn(const std::string &message) { loggerInstance.warn(message); }

/**
 * @param[in] message 日志消息
 * @brief 便利函数，记录ERROR级别日志
 */
void logError(const std::string &message) { loggerInstance.error(message); }

/**
 * @param[in] message 日志消息
 * @brief 便利函数，记录FATAL级别日志
 */
void logFatal(const std::string &message) { loggerInstance.fatal(message); }

/**
 * @param[in] level 日志级别
 * @brief 便利函数，设置日志级别
 */
void setLogLevel(LogLevel level) { loggerInstance.setLogLevel(level); }

/**
 * @param[in] filePath 日志文件路径
 * @brief 便利函数，设置日志文件路径
 */
void setLogFile(const std::string &filePath)
{
    loggerInstance.setLogFile(filePath);
}

} // namespace Common
} // namespace AgentRPC