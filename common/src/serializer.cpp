/*
 * @Author: harry
 * @Date: 2025-12-23 23:05:29
 * @Version: 1.0
 * @LastEditors: harry
 * @LastEditTime: 2025-12-29 00:26:45
 * @Description:
 * @FilePath: /AI-Communication/common/src/serializer.cpp
 */
#include "common/include/serializer.h"
#include "common/include/logger.h"

#include <google/protobuf/util/json_util.h>
#include <google/protobuf/util/message_differencer.h>
#include <sstream>
#include "serializer.h"

namespace AgentRPC
{
namespace Common
{

std::string Common::ProtobufBinarySerializer::serialize(const google::protobuf::Message &message)
{
    std::string data;
    if (!message.SerializeToString(&data))
    {
        LOG_ERROR("Failed to serialize protobuf message to binary string.");
        return "";
    }
    return data;
}

bool ProtobufBinarySerializer::deserialize(const std::string &data, google::protobuf::Message &message)
{
    if (!message.ParseFromString(data))
    {
        LOG_ERROR("Failed to deserialize protobuf message from binary string.");
        return false;
    }
    return true;
}

std::string ProtobufBinarySerializer::serializeToJson(const google::protobuf::Message &message)
{
    std::string json;
    google::protobuf::util::JsonOptions options; // 配置选项
    options.add_whitespace = true;               // 美化输出
    options.preserve_proto_field_names = true;   // 保留原始字段名
    auto status = google::protobuf::util::MessageToJsonString(message, &json, options);
    if (!status.ok())
    {
        LOG_ERROR("Failed to serialize protobuf message to JSON string: " + status.message().as_string());
        return "";
    }
    return json;
}

bool ProtobufBinarySerializer::deserializeFromJson(const std::string &json, google::protobuf::Message &message)
{
    google::protobuf::util::JsonParseOptions options; // 配置选项
    options.ignore_unknown_fields = true;             // 忽略未知字段
    options.case_insensitive_enum_parsing = true;     // 枚举解析不区分大小写
    auto status = google::protobuf::util::JsonStringToMessage(json, &message, options);
    if (!status.ok())
    {
        LOG_ERROR("Failed to deserialize protobuf message from JSON string: " + status.message().as_string());
        return false;
    }
    return true;
}

std::string ProtobufJsonSerializer::serialize(const google::protobuf::Message &message)
{
    return serializeToJson(message);
}

bool ProtobufJsonSerializer::deserialize(const std::string &data, google::protobuf::Message &message)
{
    return deserializeFromJson(data, message);
}

std::string ProtobufJsonSerializer::serializeToJson(const google::protobuf::Message &message)
{
    std::string json;
    google::protobuf::util::JsonOptions options; // 配置选项
    options.add_whitespace = false;              // 不美化输出
    options.preserve_proto_field_names = true;   // 保留原始字段名

    auto status = google::protobuf::util::MessageToJsonString(message, &json, options);
    if (!status.ok())
    {
        LOG_ERROR("Failed to serialize protobuf message to JSON string: " + status.message().as_string());
        return "";
    }

    return json;
}

bool ProtobufJsonSerializer::deserializeFromJson(const std::string &json, google::protobuf::Message &message)
{
    google::protobuf::util::JsonParseOptions options; // 配置选项
    options.ignore_unknown_fields = true;             // 忽略未知字段
    options.case_insensitive_enum_parsing = true;     // 枚举解析不区分大小写
    auto status = google::protobuf::util::JsonStringToMessage(json, &message, options);
    if (!status.ok())
    {
        LOG_ERROR("Failed to deserialize protobuf message from JSON string: " + status.message().as_string());
        return false;
    }
    return true;
}

std::unique_ptr<Serializer> SerializerFactory::createSerializer(SerializerType type)
{
    switch (type)
    {
        case PROTOBUF_BINARY: return std::make_unique<ProtobufBinarySerializer>();
        case PROTOBUF_JSON: return std::make_unique<ProtobufJsonSerializer>();
        default:
            LOG_WARN("Unknown serializer type, using binary serializer");
            return std::make_unique<ProtobufBinarySerializer>();
    }
}

std::vector<std::string> SerializerFactory::getAvailableSerializers() { return {"PROTOBUF_BINARY", "PROTOBUF_JSON"}; }

std::string MessageWrapper::serialize(Serializer &serializer) const { return serializer.serialize(any_); }

bool MessageWrapper::deserialize(const std::string &data, Serializer &serializer)
{
    return serializer.deserialize(data, any_);
}

MessageSerializer &MessageSerializer::getInstance()
{
    static MessageSerializer instance;
    return instance;
}

void MessageSerializer::initialize(SerializerFactory::SerializerType type)
{
    serializer_ = SerializerFactory::createSerializer(type);
    LOG_INFO("MessageSerializer initialized with serializer type: " + serializer_->getName());
}

std::string MessageSerializer::serializeMessage(const google::protobuf::Message &message)
{
    if (!serializer_)
    {
        LOG_ERROR("MessageSerializer not initialized.");
        return "";
    }
    return serializer_->serialize(message);
}

bool MessageSerializer::deserializeMessage(const std::string &data, google::protobuf::Message &message)
{
    if (!serializer_)
    {
        LOG_ERROR("MessageSerializer not initialized.");
        return false;
    }
    return serializer_->deserialize(data, message);
}

std::string MessageSerializer::serializeMessageToJson(const google::protobuf::Message &message)
{
    if (!serializer_)
    {
        LOG_ERROR("MessageSerializer not initialized.");
        return "";
    }
    return serializer_->serializeToJson(message);
}

bool MessageSerializer::deserializeMessageFromJson(const std::string &json, google::protobuf::Message &message)
{
    if (!serializer_)
    {
        LOG_ERROR("MessageSerializer not initialized.");
        return false;
    }
    return serializer_->deserializeFromJson(json, message);
}

} // namespace Common
} // namespace AgentRPC