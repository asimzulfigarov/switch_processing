#ifndef TRANSACTION_MANAGER_H
#define TRANSACTION_MANAGER_H

#include "transaction/transaction.h"
#include "iso8583/message.h"

const Transaction& CreateTransaction(Message request, std::optional<Message> response);

#endif //TRANSACTION_MANAGER_H