#include "iso8583/message_parser.h"

#include "iso8583/field_reader.h"

#include <arpa/inet.h>

#include <cstring>
#include <unordered_map>
#include <bitset>

constexpr std::uint16_t kLegnthBytes{2};
constexpr std::uint16_t kMtiBytes{4};
constexpr std::uint16_t kBitmapOffset{6};

std::unordered_map<std::uint16_t, std::string> ParseBitmapMessage(const MessageForDataFields& msg_for_data, const FieldRegistry& field_registry){
    std::uint64_t byte = std::stoull(msg_for_data.message.substr(kBitmapOffset, 16), nullptr, 16); // this is stupid, this should happen in ReadBitmapField
    auto bites = std::bitset<64>(byte);


    return ReadBitmapField(bites, msg_for_data, field_registry);;
}

std::string ParseMtiMessage(const std::string& message)
{
    return message.substr(kLegnthBytes, kMtiBytes);
}

std::uint16_t ParseMessageLength(const std::string& message)
{
    std::uint16_t network_length;
    memcpy(&network_length, message.data(), kLegnthBytes);

    std::uint16_t length = ntohs(network_length);
    return length;
}


Message Parse(const std::string& message, const FieldRegistry& field_registry)
{
    std::uint16_t message_length = ParseMessageLength(message);

    std::string mti_message = ParseMtiMessage(message);

    MessageForDataFields msg_for_data{message, message_length};

    std::unordered_map<std::uint16_t, std::string> data_fields = ParseBitmapMessage(msg_for_data, field_registry);

    return {message_length, mti_message, data_fields};
}