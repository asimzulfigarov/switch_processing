#include "processing/response_handler.h"

#include "iso8583/message_parser.h"
#include <iostream>

void HandleResponse(Transaction& transaction, const Message& message)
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
}