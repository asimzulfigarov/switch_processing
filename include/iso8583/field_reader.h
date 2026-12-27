#ifndef FIELD_READER_H
#define FIELD_READER_H

#include "message.h"
#include "field_definition.h"

#include <unordered_map>
#include <string>
#include <bitset>

struct MessageForDataFields{
    std::string message;
    std::uint16_t length;
};

std::uint16_t  WriteDataField(const FieldRegistry& field_registry, const std::string& data_message, uint16_t field_id, std::unordered_map<FieldId, std::string>& parsed_data_fields);

std::unordered_map<std::uint16_t, std::string> ReadBitmapField(const std::bitset<64>& bites, const MessageForDataFields& msg_for_data, const FieldRegistry& field_registry);


#endif //FIELD_READER_H