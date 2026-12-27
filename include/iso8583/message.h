#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <unordered_map>
#include <string>

enum class Mti{
    AuthorizationRequest,
    AuthorizationResponse
};

enum class FieldId{
    Pan,
    Amount
};

struct Message{
    std::uint16_t length;
    Mti mti;
    std::unordered_map<FieldId, std::string> bitmap;
};

#endif //MESSAGE_H