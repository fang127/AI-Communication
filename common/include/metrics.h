/*
 * @Author: harry
 * @Date: 2025-12-22 22:56:27
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-22 23:05:57
 * @Description: 指标监控相关
 * @FilePath: /AI-Middle-Platform/common/include/metrics.h
 */
#pragma once

#include "types.h"

#include <chrono>
#include <memory>
#include <mutex>
#include <string>

namespace AgentRPC
{
namespace Common
{

/**
 * @brief 指标类型枚举
 */
enum class MetricType
{
    COUNTER,   // 计数器
    GAUGE,     // 仪表盘
    HISTOGRAM, // 直方图
    SUMMARY    // 摘要
};

/**
 * @brief 指标值结构体
 */
struct MetricValue
{
    double value;                                    // 指标值
    std::chrono::system_clock::time_point timestamp; // 时间戳
    std::map<std::string, std::string> labels;       // 标签键值对
};

/**
 * @brief 指标基类
 */
class Metrics
{
public:
    virtual ~Metrics() = default;
    virtual MetricType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual std::map<std::string, std::string> getLabels() const = 0;
    virtual std::string toString() const = 0;
};
} // namespace Common
} // namespace AgentRPC