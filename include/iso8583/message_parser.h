#ifndef MESSAGE_PARCER_H
#define MESSAGE_PARCER_H

#include <string>
#include <cstdint>

#include "iso8583/message.h"
#include "iso8583/field_definition.h"
#include "iso8583/field_reader.h"

std::unordered_map<std::uint16_t, std::string> ParseBitmapMessage(const MessageForDataFields& msg_for_data, const FieldRegistry& field_registry);

std::string ParseMtiMessage(const std::string& message);

std::uint16_t ParseMessageLength(const std::string& message);

Message Parse(const std::string& message, const FieldRegistry& field_registry);





// class MessageParcer{
//     public:

//     void Parse();
// };

#endif //MESSAGE_PARCER_H