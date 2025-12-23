/*
 * @Author: harry
 * @Date: 2025-12-23 01:09:03
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-23 22:25:04
 * @Description: 监控指标相关实现
 * @FilePath: /AI-Communication/common/src/metrics.cpp
 */

#include "metrics.h"

#include <sstream>

namespace AgentRPC
{
namespace Common
{

CounterMetric::CounterMetric(const std::string &name,
                             const std::string &description,
                             const std::map<std::string, std::string> &labels)
    : name_(name), description_(description), labels_(labels)
{
}

std::string CounterMetric::toString() const
{
    std::ostringstream oss;
    oss << name_ << " " << value_.load();
    return oss.str();
}

void CounterMetric::increment(double value)
{
    double current = value_.load();
    // 使用 compare_exchange_weak
    // 原子加操作，原理是基于CAS（Compare-And-Swap）
    while (!value_.compare_exchange_weak(current, current + value))
    {
    }
}

void CounterMetric::set(double value) { value_.store(value); }

void CounterMetric::reset() { value_.store(0.0); }

GaugeMetric::GaugeMetric(const std::string &name,
                         const std::string &description,
                         const std::map<std::string, std::string> &labels)
    : name_(name), description_(description), labels_(labels)
{
}

std::string GaugeMetric::toString() const
{
    std::ostringstream oss;
    oss << name_ << " " << value_.load();
    return std::string();
}

void GaugeMetric::set(double value) { value_.store(value); }

void GaugeMetric::increment(double value)
{
    double current = value_.load();
    while (!value_.compare_exchange_weak(current, current + value))
    {
    }
}

void GaugeMetric::reset() { value_.store(0.0); }

void GaugeMetric::decrement(double value)
{
    double current = value_.load();
    while (!value_.compare_exchange_weak(current, current - value))
    {
    }
}

Metrics &Metrics::getInstance()
{
    static Metrics instance;
    return instance;
}

void Metrics::initialize() { initializeDefaultMetrics(); }

void Metrics::recordRpcRequest(const std::string &service,
                               const std::string &method,
                               double durationMs)
{
    std::ignore = service;
    std::ignore = method;
    std::ignore = durationMs;
    if (rpcRequestCounter_)
    {
        rpcRequestCounter_->increment();
    }
}

void Metrics::recordRpcResponse(const std::string &service,
                                const std::string &method,
                                int statusCode)
{
    std::ignore = service;
    std::ignore = method;
    std::ignore = statusCode;
}

void Metrics::recordRpcError(const std::string &service,
                             const std::string &method,
                             const std::string &errorType)
{
    std::ignore = service;
    std::ignore = method;
    std::ignore = errorType;
    if (rpcErrorCounter_)
    {
        rpcErrorCounter_->increment();
    }
}

void Metrics::recordConnection(const std::string &service, bool success)
{
    std::ignore = service;
    if (success && activeConnectionsGauge_)
    {
        activeConnectionsGauge_->increment();
    }
}

void Metrics::recordDisconnection(const std::string &service)
{
    std::ignore = service;
    if (activeConnectionsGauge_)
    {
        activeConnectionsGauge_->decrement();
    }
}

void Metrics::recordMessageSent(const std::string &messageType, size_t size)
{
    std::ignore = messageType;
    std::ignore = size;
    if (messageCounter_)
    {
        messageCounter_->increment();
    }
}

void Metrics::recordMessageReceived(const std::string &messageType, size_t size)
{
    std::ignore = messageType;
    std::ignore = size;
    if (messageCounter_)
    {
        messageCounter_->increment();
    }
}

void Metrics::recordMemoryUsage(size_t bytes)
{
    if (memoryUsageGauge_)
    {
        memoryUsageGauge_->set(static_cast<double>(bytes));
    }
}

void Metrics::recordCpuUsage(double percentage)
{
    if (cpuUsageGauge_)
    {
        cpuUsageGauge_->set(percentage);
    }
}

std::string Metrics::exportPrometheus() const
{
    std::ostringstream oss;
    if (rpcRequestCounter_)
        oss << rpcRequestCounter_->toString() << "\n";
    if (rpcErrorCounter_)
        oss << rpcErrorCounter_->toString() << "\n";
    if (activeConnectionsGauge_)
        oss << activeConnectionsGauge_->toString() << "\n";
    if (messageCounter_)
        oss << messageCounter_->toString() << "\n";
    if (memoryUsageGauge_)
        oss << memoryUsageGauge_->toString() << "\n";
    if (cpuUsageGauge_)
        oss << cpuUsageGauge_->toString() << "\n";
    return oss.str();
}

std::string Metrics::exportJson() const
{
    std::ostringstream oss;
    oss << "{";
    if (rpcRequestCounter_)
        oss << "\"rpcRequests\": " << rpcRequestCounter_->toString() << ",";
    if (rpcErrorCounter_)
        oss << "\"rpcErrors\": " << rpcErrorCounter_->get() << ",";
    if (activeConnectionsGauge_)
        oss << "\"activeConnections\": " << activeConnectionsGauge_->get();
    oss << "}";
    return oss.str();
}

} // namespace Common
} // namespace AgentRPC