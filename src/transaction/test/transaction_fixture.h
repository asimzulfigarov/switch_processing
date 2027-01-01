#ifndef TRANSACTION_FIXTURE_H
#define TRANSACTION_FIXTURE_H

#include "transaction/transaction.h"

#include <gtest/gtest.h>

class TransactionTest : public ::testing::Test{
    protected:
    inline Transaction CreateTransactionToTryClaim()
    {
        Transaction transaction{};
        transaction.stan = "123456";
        transaction.date = "1227";
        transaction.terminal_id = "TERM0001";
        return transaction;
    }
};



#endif //TRANSACTION_FIXTURE_H