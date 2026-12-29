#ifndef TRANSACTION_REPOSITORY_H
#define TRANSACTION_REPOSITORY_H

#include "transaction/transaction.h"
#include "config/config_data.h"

void InsertTransactionTable(const Transaction& transaction, const Config& config);

void GetTransactionTable(const Transaction& transaction, const Config& config);

#endif //TRANSACTION_REPOSITORY_H