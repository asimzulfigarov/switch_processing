#include "transaction/transaction_manager.h"


Transaction CreateTransaction(Message request)
{
    std::uint64_t id{0};
    return {id, request, {}, TransactionState::Received};
}