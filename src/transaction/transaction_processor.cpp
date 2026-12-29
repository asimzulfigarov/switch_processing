#include "transaction/transaction_processor.h"

#include "routing/router.h"
#include "networking/tcp_server.h"
#include "transaction/transaction_manager.h"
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
        return {0, 1}; 
    } 

    std::cout << "ValidateTransaction: Transaction is valid!" << std::endl;

    // Create Transaction

    auto transaction = CreateTransaction(merchant_request);

    // Insert Transaction in DataBase

    InsertTransactionTable(transaction, config);

    // Route to Bank and receive

    auto routing_adresses = LoadRoutingAdresses("config/routing.json");
    const auto& bank_data = RouteTransaction(merchant_request, routing_adresses);
    if (bank_data.Error){
        std::cerr << "Main.cpp: Could not start Routing TCP client" << std::endl;
    }

    SendMessageToServer(bank_data.ClientSocket, merchant_request_frame);

    // Receive, Parse, Handle returned message

    const auto bank_response_frame = ReceiveFromServer(bank_data.ClientSocket);
    const auto& bank_response = Parse(bank_response_frame, config.FieldRegistry);
    transaction.response = bank_response;
    HandleResponse(transaction, bank_response);

    // Return the message back

    SendMessageToClient(accepted_socket, bank_response_frame);

    return bank_data;
}