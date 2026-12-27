#ifndef MESSAGE_H
#define MESSAGE_H

#include <cstdint>
#include <unordered_map>
#include <string>

enum class FieldId{
    Pan,
    Amount
};

struct Message{
    std::uint16_t length;
    std::string mti;
    std::unordered_map<std::uint16_t, std::string> data_fields;
};

#endif //MESSAGE_H