#ifndef MERCHANT_SIMULATOR_H
#define MERCHANT_SIMULATOR_H

#include <cstdint>

struct Payload
{
    char message[200];   
    uint16_t length;
};

Payload AddLengthPrefix(const char* payload);

int StartTCPClient();


#endif //MERCHANT_SIMULATOR_H