#include "transaction/transaction_manager.h"


Transaction CreateTransaction(const Message& request)
{
    return InitialiseTransaction(request);
}

Transaction InitialiseTransaction(const Message& request)
{
    const std::uint64_t transaction_amount = std::stoll(request.data_fields.at(4U));
    const auto& currency = request.data_fields.at(49U);
    const auto& stan = request.data_fields.at(11U);
    const auto& date = request.data_fields.at(13U);
    const auto& terminal_id = request.data_fields.at(41U);

    return {0, request, transaction_amount, currency, request.mti,
        {}, TransactionState::Received, {}, stan, date, terminal_id};
}

//update
//const auto& response_code = transaction.response->data_fields.at(39U);