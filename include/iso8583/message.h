#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>

enum class Mti{
    AuthorizationRequest,
    AuthorizationResponse
};

struct Message{
    std::uint16_t length;
    Mti mti;
};

#endif //MESSAGE_H