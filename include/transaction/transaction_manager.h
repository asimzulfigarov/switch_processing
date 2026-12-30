#ifndef TRANSACTION_MANAGER_H
#define TRANSACTION_MANAGER_H

#include "transaction/transaction.h"
#include "iso8583/message.h"

Transaction CreateTransaction(const Message& request);

Transaction InitialiseTransaction(const Message& request);

#endif //TRANSACTION_MANAGER_H