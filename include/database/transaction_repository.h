#ifndef TRANSACTION_REPOSITORY_H
#define TRANSACTION_REPOSITORY_H

#include "transaction/transaction.h"
#include "config/config_data.h"

std::uint64_t InsertTransactionTable(const Transaction& transaction, const Config& config);

void UpdateTransactionStateTable(const Transaction& transaction, const Config& config);

void SetReversedStateTransactionTable(const Transaction& transaction, const Config& config);

bool GetTransactionToClaim(const Transaction& transaction, const Config& config);

#endif //TRANSACTION_REPOSITORY_H