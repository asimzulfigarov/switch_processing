#include "transaction/transaction_manager.h"


const Transaction& CreateTransaction(Message request, std::optional<Message> response)
{
    int id{0};
    Transaction{id, request, response, TransactionState::Received};
}