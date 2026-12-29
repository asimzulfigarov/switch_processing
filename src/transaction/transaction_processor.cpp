#include "transaction/transaction_processor.h"

#include "routing/router.h"
#include "networking/tcp_server.h"
#include "transaction/transaction_manager.h"
#include "processing/response_handler.h"
#include "iso8583/message_parser.h"

#include <iostream>

ClientData ProcessTransaction(const ValidationRules& validation_rules, const Message& parsed_message, const std::string merchant_request_frame, int accepted_socket, const FieldRegistry& field_registry){

    // validate

    auto is_valid_transaction = ValidateTransaction(parsed_message, validation_rules);
    if(!is_valid_transaction)
    {
        std::cout << "ValidateTransaction: Transaction is not valid!" << std::endl;
        return {0, 1}; 
    } 

    std::cout << "ValidateTransaction: Transaction is valid!" << std::endl;

    // Create Transaction

    auto transaction = CreateTransaction(parsed_message);

    // Route to Bank and receive

    auto routing_adresses = LoadRoutingAdresses("config/routing.json");
    const auto& bank_data = RouteTransaction(parsed_message, routing_adresses);
    if (bank_data.Error){
        std::cerr << "Main.cpp: Could not start Routing TCP client" << std::endl;
    }

    SendMessageToServer(bank_data.ClientSocket, merchant_request_frame);

    // Receive, Parse, Handle returned message

    const auto bank_response_frame = ReceiveFromServer(bank_data.ClientSocket);
    const auto& bank_response = Parse(bank_response_frame, field_registry);
    transaction.response = bank_response;
    HandleResponse(transaction, bank_response);

    // Return the message back

    SendMessageToClient(accepted_socket, bank_response_frame);

    return bank_data;
}