#include "database/transaction_repository.h"

#include <pqxx/pqxx>
#include <iostream>

std::uint64_t InsertTransactionTable(const Transaction& transaction, const Config& config)
{
    pqxx::work work(config.Database);

    pqxx::result result = work.exec_params(
                                            "INSERT INTO transactions "
                                            "(amount, currency, mti, state, response_code, stan) "
                                            "VALUES ($1, $2, $3, $4, NULL, $5, $6, $7) RETURNING id",
        transaction.amount,
        transaction.currency,
        transaction.mti,
        StateToString(transaction.state),
        transaction.stan,
        transaction.date,
        transaction.terminal_id
    );

    const auto id = result[0]["id"].as<std::uint64_t>();
    work.commit();
    return id;
}

void UpdateTransactionTable(const Transaction& transaction, const Config& config)
{
    pqxx::work work(config.Database);

    pqxx::result result = work.exec_params(
                                            "UPDATE transactions "
                                            "SET state = $1, response_code = $2 "
                                            "WHERE id = $3",
        StateToString(transaction.state),
        transaction.response_code,
        transaction.id
    );

    work.commit();
}

bool GetTransactionToClaim(const Transaction& transaction, const Config& config)
{
    pqxx::work work(config.Database);

    pqxx::result result = work.exec_params(
                                "SELECT id "
                                "FROM transactions "
                                "WHERE stan = $1 "
                                "AND transaction_date = $2 "
                                "AND terminal_id = $3 ",
        transaction.stan,
        transaction.date,
        transaction.terminal_id
                            );
    work.commit();

    if (result.empty())
            return true;

    return false;
}

