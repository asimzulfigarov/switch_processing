#include "database/transaction_repository.h"

#include <pqxx/pqxx>
#include <iostream>

void InsertTransactionTable(const Transaction& transaction, const Config& config)
{
    pqxx::work work(config.Database);

    pqxx::result result = work.exec_params(
                                            "INSERT INTO transactions "
                                            "(amount, currency, mti, state, response_code, stan) "
                                            "VALUES ($1, $2, $3, $4, NULL, $5)",
        transaction.transaction_amount,
        transaction.currency,
        transaction.mti,
        StateToString(transaction.state),
        transaction.stan
    );

    work.commit();
}

void GetTransactionTable(const Transaction& transaction, const Config& config)
{
    pqxx::work work(config.Database);

    pqxx::row row = work.exec1("SELECT id, amount, mti FROM transactions WHERE id = 1");

    auto id = row["id"].as<std::int64_t>();
    auto amount = row["amount"].as<std::int64_t>();
    auto mti = row["mti"].as<std::string>();

    std::cout << id << std::endl;
    std::cout << amount << std::endl;
    std::cout << mti << std::endl;
    work.commit();
}

