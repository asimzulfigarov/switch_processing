#include "processing/response_handler.h"

#include "iso8583/message_parser.h"
#include "database/transaction_repository.h"
#include <iostream>

std::uint64_t HandleRequest(Transaction& transaction, const Message& request, const Config& config)
{
    if (transaction.mti == "0400")  // tmp
    {
        const auto& original_data_elements = request.data_fields.at(90U);
        transaction.original_data_elements.mti = original_data_elements.substr(0, 4);
        transaction.original_data_elements.stan = original_data_elements.substr(4, 6);
    }
    return InsertTransactionTable(transaction, config);
}

void HandleResponse(Transaction& transaction, const Message& message, const Config& config)
{
    if (!transaction.response.has_value())
    {
        std::cout << "ProcessTransaction: HandleResponse failed - response from bank is empty";
    }
    const auto& code = message.data_fields.at(39U);
    transaction.response_code = code;

    if (code == "00") {
        transaction.state = TransactionState::Approved;
    } else {
        transaction.state = TransactionState::Declined;
    }

    if (transaction.mti == "0400")  // tmp
    {
        SetReversedStateTransactionTable(transaction, config);
    }

    UpdateTransactionStateTable(transaction, config);
}


