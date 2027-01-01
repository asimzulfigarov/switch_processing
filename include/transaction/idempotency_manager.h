#ifndef IDEMPOTENCY_MANAGER_H
#define IDEMPOTENCY_MANAGER_H

#include "transaction/transaction.h"
#include "config/config_data.h"

bool TryClaimTransaction(const Transaction& transaction, const Config& config);

#endif //IDEMPOTENCY_MANAGER_H