#ifndef MERCHANT_SIMULATOR_H
#define MERCHANT_SIMULATOR_H

#include <cstdint>
#include <string>

struct Payload
{
    char message[200];   
    uint16_t length;
};

Payload AddLengthPrefix(const char* payload);

int StartTCPClient(const std::string& payload);


#endif //MERCHANT_SIMULATOR_H