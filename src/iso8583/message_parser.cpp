#include "iso8583/message_parser.h"

#include <arpa/inet.h>

#include <cstring>
#include <unordered_map>
#include <iostream>

constexpr std::uint16_t kLegnthBytes{2};
constexpr std::uint16_t kMtiBytes{4};

static const std::unordered_map<std::string, Mti> mti_by_code{
    {"0100", Mti::AuthorizationRequest},
    {"0110", Mti::AuthorizationResponse},
};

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
    
}

std::uint16_t ParseMessageLength(const std::string& message)
{
    std::uint16_t network_length;
    memcpy(&network_length, message.data(), kLegnthBytes);

    std::uint16_t length = ntohs(network_length);
    return length;
}


Message Parse(const std::string& message)
{
    std::uint16_t message_length = ParseMessageLength(message);

    Mti mti_message = ParseMtiMessage(message);

    return {message_length, mti_message};
}