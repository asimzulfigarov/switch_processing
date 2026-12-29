#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "iso8583/message.h"

#include <cstdint>   
#include <optional>  
#include <string>


enum class TransactionState
{
    Received, 
    AwaitingResponse, 
    Approved, 
    Declined
};

struct Transaction
{
    std::uint64_t id;
    Message request;
    std::optional<Message> response;
    TransactionState state;
};



#endif //TRANSACTION_H