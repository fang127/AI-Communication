/*
 * @Author: harry
 * @Date: 2025-12-23 23:05:19
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-29 00:15:44
 * @Description: 序列化器
 * @FilePath: /AI-Communication/common/include/serializer.h
 */

#pragma once

#include <google/protobuf/message.h>
#include <google/protobuf/any.pb.h>
#include <string>
#include <memory>
#include <vector>

namespace AgentRPC
{
namespace Common
{

/**
 * @brief 序列化器基类
 */
class Serializer
{
public:
    virtual ~Serializer() = default;

    /**
     * @param[in] message protobuf消息
     * @brief 序列化protobuf消息
     * @return 序列化数据
     */
    virtual std::string serialize(const google::protobuf::Message &message) = 0;

    /**
     * @param[in] data 序列化数据
     * @param[out] message protobuf消息
     * @brief 反序列化protobuf消息
     * @return 是否反序列化成功
     */
    virtual bool deserialize(const std::string &data, google::protobuf::Message &message) = 0;

    /**
     * @param[in] message protobuf消息
     * @brief 将protobuf消息序列化为JSON字符串
     * @return std::string
     */
    virtual std::string serializeToJson(const google::protobuf::Message &message) = 0;

    /**
     * @param[in] json JSON字符串
     * @param[out] message protobuf消息
     * @brief 将JSON字符串反序列化为protobuf消息
     * @return 是否反序列化成功
     */
    virtual bool deserializeFromJson(const std::string &json, google::protobuf::Message &message) = 0;

    /**
     * @brief 获取序列化器名称
     * @return 序列化器名称
     */
    virtual std::string getName() const = 0;
};

/**
 * @brief Protobuf二进制序列化器
 */
class ProtobufBinarySerializer : public Serializer
{
public:
    ProtobufBinarySerializer() = default;
    ~ProtobufBinarySerializer() override = default;

    std::string serialize(const google::protobuf::Message &message) override;
    bool deserialize(const std::string &data, google::protobuf::Message &message) override;
    std::string serializeToJson(const google::protobuf::Message &message) override;
    bool deserializeFromJson(const std::string &json, google::protobuf::Message &message) override;
    std::string getName() const override { return "ProtobufBinary"; }
};

/**
 * @brief Protobuf JSON序列化器
 */
class ProtobufJsonSerializer : public Serializer
{
public:
    ProtobufJsonSerializer() = default;
    ~ProtobufJsonSerializer() override = default;

    std::string serialize(const google::protobuf::Message &message) override;
    bool deserialize(const std::string &data, google::protobuf::Message &message) override;
    std::string serializeToJson(const google::protobuf::Message &message) override;
    bool deserializeFromJson(const std::string &json, google::protobuf::Message &message) override;
    std::string getName() const override { return "ProtobufJson"; }
};

/**
 * @brief 序列化器工厂类
 */
class SerializerFactory
{
public:
    enum SerializerType
    {
        PROTOBUF_BINARY,
        PROTOBUF_JSON
    };

    /**
     * @brief 创建序列化器
     * @param[in] type 序列化器类型
     * @return std::unique_ptr<Serializer>
     */
    static std::unique_ptr<Serializer> createSerializer(SerializerType type);

    /**
     * @brief 获取可用的序列化器名称列表
     * @return std::vector<std::string>
     */
    static std::vector<std::string> getAvailableSerializers();
};

/**
 * @brief 消息包装类
 * @details 使用Protobuf的Any类型进行消息包装和解包
 * @description: 在 RPC/Agent
 * 这种框架里，你经常遇到一个现实需求：同一个队列/缓存/日志通道/事件总线里，需要传不同类型的
 * protobuf 消息。
 * 为了实现这个需求，你需要一个通用的消息包装类，能够将任意类型的 protobuf
 * 消息包装到一个统一的类型中进行传输和存储。 这个类就是 MessageWrapper。
 * 它利用了 Protobuf 的 Any 类型，能够动态地存储和识别不同类型的消息。
 * 你可以使用 wrap 方法将任意 protobuf 消息包装到 Any 类型中，使用 unwrap
 * 方法将其解包回原始类型。
 * 这样，你就可以在同一个通道中传输不同类型的消息，而不需要为每种消息定义单独的传输格式。
 */
class MessageWrapper
{
public:
    MessageWrapper() = default;
    ~MessageWrapper() = default;

    /**
     * @brief 将消息包装到Any类型中
     * @param[in] message 要包装的消息
     */
    template <typename T>
    void wrap(const T &message)
    {
        any_.PackFrom(message);
    }

    /**
     * @brief 从Any类型中解包消息
     * @param[out] message 解包后的消息
     */
    template <typename T>
    bool unwrap(T &message)
    {
        return any_.UnpackTo(&message);
    }

    /**
     * @brief 获取消息的类型URL
     * @return std::string
     */
    std::string getTypeUrl() const { return any_.type_url(); }

    /**
     * @brief 设置消息的类型URL
     * @param[in] typeUrl 类型URL
     */
    void setTypeUrl(const std::string &typeUrl) { any_.set_type_url(typeUrl); }

    /**
     * @brief 使用指定的序列化器序列化包装的消息
     * @param[in] serializer 序列化器
     * @return 序列化后的字符串
     */
    std::string serialize(Serializer &serializer) const;

    /**
     * @brief 使用指定的序列化器反序列化数据到包装的消息中
     * @param[in] data 序列化数据
     * @param[in] serializer 序列化器
     * @return 是否反序列化成功
     */
    bool deserialize(const std::string &data, Serializer &serializer);

    /**
     * @brief 获取内部的Any对象
     * @return const google::protobuf::Any&
     */
    const google::protobuf::Any &getAny() const { return any_; }

    /**
     * @brief 获取可变的内部Any对象
     * @return google::protobuf::Any&
     */
    google::protobuf::Any &getMutableAny() { return any_; }

private:
    google::protobuf::Any any_; // 使用Protobuf的Any类型进行消息包装
};

/**
 * @brief 消息序列化器单例类
 */
class MessageSerializer
{
public:
    /**
     * @brief 获取单例实例
     * @return MessageSerializer&
     */
    static MessageSerializer &getInstance();

    /**
     * @brief 初始化序列化器
     * @param[in] type 序列化器类型
     */
    void initialize(SerializerFactory::SerializerType type = SerializerFactory::PROTOBUF_BINARY);

    /**
     * @brief 序列化消息
     * @param[in] message protobuf消息
     * @return 序列化数据
     */
    std::string serializeMessage(const google::protobuf::Message &message);

    /**
     * @brief 反序列化消息
     * @param[in] data 序列化数据
     * @param[out] message protobuf消息
     * @return 是否反序列化成功
     */
    bool deserializeMessage(const std::string &data, google::protobuf::Message &message);

    /**
     * @brief 将消息序列化为JSON字符串
     * @param[in] message protobuf消息
     * @return std::string JSON字符串
     */
    std::string serializeMessageToJson(const google::protobuf::Message &message);

    /**
     * @brief 将JSON字符串反序列化为消息
     * @param[in] json JSON字符串
     * @param[in] message protobuf消息
     * @return 是否反序列化成功
     */
    bool deserializeMessageFromJson(const std::string &json, google::protobuf::Message &message);

    /**
     * @brief 将消息包装到MessageWrapper中
     * @param[in] message 要包装的消息
     * @return MessageWrapper
     */
    template <typename T>
    MessageWrapper wrapMessage(const T &message)
    {
        MessageWrapper wrapper;
        wrapper.wrap(message);
        return wrapper;
    }

    /**
     * @brief 从MessageWrapper中解包消息
     * @param[in] wrapper 消息包装器
     * @param[out] message 解包后的消息
     * @return 是否解包成功
     */
    template <typename T>
    bool unwrapMessage(const MessageWrapper &wrapper, T &message)
    {
        return wrapper.unwrap(message);
    }

    /**
     * @brief 获取当前使用的序列化器
     * @return Serializer*
     */
    Serializer *getSerializer() { return serializer_.get(); }

private:
    MessageSerializer() = default;
    ~MessageSerializer() = default;
    MessageSerializer(const MessageSerializer &) = delete;
    MessageSerializer &operator=(const MessageSerializer &) = delete;

    std::unique_ptr<Serializer> serializer_; // 序列化器实例
};

// 便捷宏定义
#define SERIALIZER_MESSAGE(msg) MessageSerializer::getInstance().serializeMessage(msg)
#define DESERIALIZE_MESSAGE(data, msg) MessageSerializer::getInstance().deserializeMessage(data, msg)
#define SERIALIZE_TO_JSON(msg) MessageSerializer::getInstance().serializeMessageToJson(msg)
#define DESERIALIZE_FROM_JSON(json, msg) MessageSerializer::getInstance().deserializeMessageFromJson(json, msg)

} // namespace Common
} // namespace AgentRPC