#include "transaction/transaction_manager.h"


Transaction CreateTransaction(const Message& request)
{
    std::uint64_t id{0};
    return InitialiseTransaction(id, request);
}

Transaction InitialiseTransaction(std::uint64_t id, const Message& request)
{
    const std::uint64_t transaction_amount = std::stoll(request.data_fields.at(4U));
    const auto& currency = request.data_fields.at(49U);
    const auto& stan = request.data_fields.at(11U);

    return {id, request, transaction_amount, currency, request.mti,
        {}, TransactionState::Received, {}, stan};
}

//update
//const auto& response_code = transaction.response->data_fields.at(39U);