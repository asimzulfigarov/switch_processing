#include "transaction/transaction.h"

#include <stdexcept>

std::string StateToString(TransactionState state)
{
    switch (state) {
        case TransactionState::Received:
            return "Received";
        case TransactionState::AwaitingResponse:
            return "AwaitingResponse";
        case TransactionState::Approved:
            return "Approved";
        case TransactionState::Declined:
            return "Declined";
        case TransactionState::Reversed:
            return "Reversed";
    }

    throw std::invalid_argument("Unknown transaction state");
}