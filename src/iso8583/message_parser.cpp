#include "iso8583/message_parser.h"

#include <arpa/inet.h>

#include <cstring>



std::uint16_t ParseMessageLength(const std::string& message)
{
    std::uint16_t network_length;
    memcpy(&network_length, message.data(), 2);

    std::uint16_t length = ntohs(network_length);
    return length;
}


ParseResult Parse(const std::string& message)
{
    std::uint16_t message_length = ParseMessageLength(message);

    return {message_length};
}