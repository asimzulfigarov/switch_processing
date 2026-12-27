#ifndef MESSAGE_PARCER_H
#define MESSAGE_PARCER_H

#include <string>
#include <cstdint>

#include "iso8583/message.h"


Mti ParseMtiMessage(const std::string& message);

std::uint16_t ParseMessageLength(const std::string& message);

Message Parse(const std::string& message);





// class MessageParcer{
//     public:

//     void Parse();
// };

#endif //MESSAGE_PARCER_H