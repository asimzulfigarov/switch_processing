#ifndef MESSAGE_PARCER_H
#define MESSAGE_PARCER_H

#include <string>
#include <cstdint>

#include "iso8583/message.h"
#include "iso8583/field_definition.h"

std::unordered_map<FieldId, std::string> ParseBitmapMessage(const std::string& message, const FieldRegistry& field_registry);

Mti ParseMtiMessage(const std::string& message);

std::uint16_t ParseMessageLength(const std::string& message);

Message Parse(const std::string& message, const FieldRegistry& field_registry);





// class MessageParcer{
//     public:

//     void Parse();
// };

#endif //MESSAGE_PARCER_H