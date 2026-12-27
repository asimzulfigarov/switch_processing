#ifndef MESSAGE_PARCER_H
#define MESSAGE_PARCER_H

#include <string>
#include <cstdint>


struct ParseResult{
    std::uint16_t message_length;
};

std::uint16_t ParseMessageLength(const std::string& message);

ParseResult Parse(const std::string& message);





// class MessageParcer{
//     public:

//     void Parse();
// };

#endif //MESSAGE_PARCER_H