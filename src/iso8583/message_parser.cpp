#include "iso8583/message_parser.h"

#include "iso8583/field_reader.h"

#include <arpa/inet.h>

#include <cstring>
#include <unordered_map>
#include <iostream>
#include <bitset>

constexpr std::uint16_t kLegnthBytes{2};
constexpr std::uint16_t kMtiBytes{4};
constexpr std::uint16_t kBitmapOffset{6};

static const std::unordered_map<std::string, Mti> mti_by_code{
    {"0100", Mti::AuthorizationRequest},
    {"0110", Mti::AuthorizationResponse},
};

std::unordered_map<FieldId, std::string> ParseBitmapMessage(const std::string& message, const FieldRegistry& field_registry){
    int byte = std::stoi(message.substr(kBitmapOffset, 16), nullptr, 16);
    auto bites = std::bitset<8>(byte);

    ReadBitmapField(bites, message, field_registry);

    return {};
}

Mti ParseMtiMessage(const std::string& message)
{
    Mti mti_message;
    std::string received = message.substr(kLegnthBytes, kMtiBytes);

    if(mti_by_code.find(received) != mti_by_code.cend())
    {
        mti_message = mti_by_code.at(received);
    }
    else
    {
        std::cerr << "Message Parcer: Non-existent Mti Code\n"; 
    }
    return mti_message;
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

    Mti mti_message = ParseMtiMessage(message);

    std::unordered_map<FieldId, std::string> bitmap = ParseBitmapMessage(message, field_registry);

    return {message_length, mti_message, bitmap};
}