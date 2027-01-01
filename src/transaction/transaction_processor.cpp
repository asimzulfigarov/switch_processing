#include "transaction/transaction_processor.h"

#include "routing/router.h"
#include "networking/tcp_server.h"
#include "transaction/transaction_manager.h"
#include "transaction/idempotency_manager.h"
#include "processing/response_handler.h"
#include "iso8583/message_parser.h"
#include "database/transaction_repository.h"

#include <iostream>

ClientData ProcessTransaction(const Message& merchant_request, const std::string& merchant_request_frame, int accepted_socket, const Config& config)
{
    // validate

    auto is_valid_transaction = ValidateTransaction(merchant_request, config.ValidationRules);
    if(!is_valid_transaction)
    {
        std::cout << "ValidateTransaction: Transaction is not valid!" << std::endl;
        return {-1, 1}; 
    } 

    std::cout << "ValidateTransaction: Transaction is valid!" << std::endl;

    // Create Transaction & Try claim a transaction

    auto transaction = CreateTransaction(merchant_request);
    if (!TryClaimTransaction(transaction, config)) {
        std::cout << "Duplicate payment\n";
        return {-1, 1};
    }

    // Insert Transaction in DataBase & save its id

    const auto inserted_transaction_id = InsertTransactionTable(transaction, config);
    transaction.id = inserted_transaction_id;

    // Route to Bank & send Message & update Transaction state in database

    auto routing_adresses = LoadRoutingAdresses("config/routing.json");
    auto bank_data = RouteTransaction(merchant_request, routing_adresses);
    if (bank_data.Error){
        std::cerr << "Transaction Processor: ProcessTransaction(): Could not start Routing TCP client. Error code is: "<< bank_data.Error << std::endl;
        return {-1, bank_data.Error};
    }

    SendMessageToServer(bank_data.ClientSocket, merchant_request_frame);
    transaction.state = TransactionState::AwaitingResponse;
    UpdateTransactionTable(transaction, config);

    // Receive, Parse, Handle returned message

    const auto bank_response_frame = ReceiveFromServer(bank_data.ClientSocket);
    const auto& bank_response = Parse(bank_response_frame, config.FieldRegistry);
    transaction.response = bank_response;
    HandleResponse(transaction, bank_response);
    UpdateTransactionTable(transaction, config);

    // Return the message back

    SendMessageToClient(accepted_socket, bank_response_frame);

    bank_data.Error = 0;
    return bank_data;
}