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
    std::uint64_t transaction_amount;
    std::string currency;
    std::string mti;
    std::optional<Message> response = std::nullopt;
    TransactionState state;
    std::optional<std::string> response_code = std::nullopt;
    std::string stan;
};

std::string StateToString(TransactionState state);


#endif //TRANSACTION_H