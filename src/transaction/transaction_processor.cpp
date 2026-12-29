#include "transaction/transaction_processor.h"

#include "routing/router.h"
#include "networking/tcp_server.h"

#include <iostream>

ClientData ProcessTransaction(const ValidationRules& validation_rules, const Message& parsed_message, const std::string& response, int accepted_socket){

    // validate

    
    auto is_valid_transaction = ValidateTransaction(parsed_message, validation_rules);

    if(!is_valid_transaction)
    {
        std::cout << "ValidateTransaction: Transaction is not valid!" << std::endl;
        return {0, 1}; 
    } 

    std::cout << "ValidateTransaction: Transaction is valid!" << std::endl;
    // Create Transaction


    // Route to Bank and receive


    auto routing_adresses = LoadRoutingAdresses("config/routing.json");

    const auto& client_data = RouteTransaction(parsed_message, routing_adresses);

    if (client_data.Error){
        std::cerr << "Main.cpp: Could not start Routing TCP client" << std::endl;
    }

    SendMessageToServer(client_data.ClientSocket, response);

    const auto rcvd_msg_from_bank = ReceiveFromServer(client_data.ClientSocket);

    // Return the message back

    SendMessageToClient(accepted_socket, rcvd_msg_from_bank);

    return client_data;
}