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
    {"0200", Mti::FinancialRequest},
};

std::unordered_map<std::uint16_t, std::string> ParseBitmapMessage(const MessageForDataFields& msg_for_data, const FieldRegistry& field_registry){
    std::uint64_t byte = std::stoull(msg_for_data.message.substr(kBitmapOffset, 16), nullptr, 16); // this is stupid, this should happen in ReadBitmapField
    auto bites = std::bitset<64>(byte);


    return ReadBitmapField(bites, msg_for_data, field_registry);;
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

    MessageForDataFields msg_for_data{message, message_length};

    std::unordered_map<std::uint16_t, std::string> data_fields = ParseBitmapMessage(msg_for_data, field_registry);

    return {message_length, mti_message, data_fields};
}