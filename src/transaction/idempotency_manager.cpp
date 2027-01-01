#include "transaction/idempotency_manager.h"

#include "database/transaction_repository.h"


bool TryClaimTransaction(const Transaction& transaction, const Config& config)
{
    const auto IsTransactionUnique = GetTransactionToClaim(transaction, config);

    return IsTransactionUnique;
}