/*
 * @Author: harry
 * @Date: 2025-12-22 22:56:27
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-23 01:05:17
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
class Metric
{
public:
    virtual ~Metric() = default;
    virtual MetricType getType() const = 0;
    virtual std::string getName() const = 0;
    virtual std::string getDescription() const = 0;
    virtual std::map<std::string, std::string> getLabels() const = 0;
    virtual std::string toString() const = 0;
};

/**
 * @brief 计数器指标类
 */
class CounterMetric : public Metric
{
public:
    /**
     * @param[in] name 指标名称
     * @param[in] description 指标描述
     * @param[in] labels 标签键值对
     * @brief 构造函数
     */
    CounterMetric(const std::string &name,
                  const std::string &description = "",
                  const std::map<std::string, std::string> &labels = {});

    ~CounterMetric() = default;

    /**
     * @brief 获取指标类型
     * @return 指标类型
     */
    MetricType getType() const override { return MetricType::COUNTER; }

    /**
     * @brief 获取指标名称
     * @return 指标名称
     */
    std::string getName() const override { return name_; }

    /**
     * @brief 获取指标描述
     * @return 指标描述
     */
    std::string getDescription() const override { return description_; }

    /**
     * @brief 获取标签键值对
     * @return 标签键值对
     */
    std::map<std::string, std::string> getLabels() const override
    {
        return labels_;
    }

    /**
     * @brief 将指标转换为字符串
     * @return 指标字符串
     */
    std::string toString() const override;

    /**
     * @brief 增加指标值
     * @param[in] value 增加的值，默认为1.0
     */
    void increment(double value = 1.0);

    /**
     * @param[in] value 设置指标值
     * @brief 设置指标值
     */
    void set(double value);

    /**
     * @brief 获取当前指标值
     * @return 当前指标值
     */
    double get() const { return value_.load(); }

    /**
     * @brief 重置指标值为0
     */
    void reset();

private:
    std::string name_;                          // 指标名称
    std::string description_;                   // 指标描述
    std::map<std::string, std::string> labels_; // 标签键值对
    std::atomic<double> value_{0.0};            // 指标值
};

/**
 * @brief 仪表盘指标类
 */
class GaugeMetric : public Metric
{
public:
    GaugeMetric(const std::string &name,
                const std::string &description = "",
                const std::map<std::string, std::string> &labels = {});

    ~GaugeMetric() = default;

    MetricType getType() const override { return MetricType::GAUGE; }
    std::string getName() const override { return name_; }
    std::string getDescription() const override { return description_; }
    std::map<std::string, std::string> getLabels() const override
    {
        return labels_;
    }
    std::string toString() const override;

    void set(double value);
    void increment(double value = 1.0);
    double get() const { return value_.load(); }
    void reset();

    /**
     * @param[in] value 减少的值，默认为1.0
     * @brief 减少指标值
     */
    void decrement(double value = 1.0);

private:
    std::string name_;                          // 指标名称
    std::string description_;                   // 指标描述
    std::map<std::string, std::string> labels_; // 标签键值对
    std::atomic<double> value_{0.0};            // 指标值
};

/**
 * @brief 指标管理类（懒汉单例模式）
 */
class Metrics
{
public:
    /**
     * @brief 获取单例实例
     * @return
     */
    static Metrics &getInstance();

    /**
     * @brief 初始化指标系统
     */
    void initialize();

    /**
     * @param[in] service 服务名称
     * @param[in] method 方法名称
     * @param[in] duration_ms 请求持续时间（毫秒）
     * @brief 记录RPC请求指标
     */
    void recordRpcRequest(const std::string &service,
                          const std::string &method,
                          double durationMs);

    /**
     * @param[in] service 服务名称
     * @param[in] method 方法名称
     * @param[in] statusCode 响应状态码
     * @brief 记录RPC响应指标
     */
    void recordRpcResponse(const std::string &service,
                           const std::string &method,
                           int statusCode);

    /**
     * @param[in] service 服务名称
     * @param[in] method 方法名称
     * @param[in] errorType 错误类型
     * @brief 记录RPC错误指标
     */
    void recordRpcError(const std::string &service,
                        const std::string &method,
                        const std::string &errorType);

    /**
     * @param[in] service 服务名称
     * @param[in] success 是否连接成功
     * @brief 记录连接和断开连接指标
     */
    void recordConnection(const std::string &service, bool success);

    /**
     * @param[in] service 服务名称
     * @brief 记录断开连接指标
     */
    void recordDisconnection(const std::string &service);

    /**
     * @param[in] messageType 消息类型
     * @param[in] size 消息大小
     * @brief 记录消息发送指标
     */
    void recordMessageSent(const std::string &messageType, size_t size);

    /**
     * @param[in] messageType 消息类型
     * @param[in] size 消息大小
     * @brief 记录消息接收指标
     */
    void recordMessageReceived(const std::string &messageType, size_t size);

    /**
     * @param[in] bytes 内存使用字节数
     * @brief 记录内存使用指标
     */
    void recordMemoryUsage(size_t bytes);

    /**
     * @param[in] percentage CPU使用百分比
     * @brief 记录CPU使用指标
     */
    void recordCpuUsage(double percentage);

    /**
     * @brief 导出指标为Prometheus格式
     * @return Prometheus格式的指标字符串
     */
    std::string exportPrometheus() const;

    /**
     * @brief 导出指标为JSON格式
     * @return JSON格式的指标字符串
     */
    std::string exportJson() const;

private:
    Metrics() = default;
    ~Metrics() = default;
    Metrics(const Metrics &) = delete;
    Metrics &operator=(const Metrics &) = delete;

    /**
     * @brief 初始化默认指标
     */
    void initializeDefaultMetrics();

    std::shared_ptr<CounterMetric> rpcRequestCounter_;    // RPC请求计数器
    std::shared_ptr<CounterMetric> rpcErrorCounter_;      // RPC错误计数器
    std::shared_ptr<GaugeMetric> activeConnectionsGauge_; // 活跃连接数仪表盘
    std::shared_ptr<CounterMetric> messageCounter_;       // 消息计数器
    std::shared_ptr<GaugeMetric> memoryUsageGauge_;       // 内存使用仪表盘
    std::shared_ptr<GaugeMetric> cpuUsageGauge_;          // CPU使用仪表盘
};

} // namespace Common
} // namespace AgentRPC