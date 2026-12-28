#include <iostream>


#include "networking/tcp_server.h"
#include "networking/tcp_client.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h" 
#include "iso8583/field_definition.h"
#include "transaction/transaction_validator.h"
#include "routing/router.h"

#include <unistd.h>

#include <string>



int main(){

    std::cout << "Program start" << std::endl;


    // Parsing

    auto field_registry = LoadFieldRegistry("config/data_elements.json");

    auto [response, accepted_socket, server_socket, error] = StartTCPServer(12345);

    if (error)
    {
        std::cerr << "Main.cpp: Cannot start TCP server Error code is " << error << std::endl;
    }

    const auto& parsed_transaction = Parse(response, field_registry);

    std::cout << "Message length is: " << parsed_transaction.length << std::endl;

    if(parsed_transaction.mti == "0100"){
        std::cout << "MTI is: " << "AuthorizationRequest" << std::endl;
    }
    else if (parsed_transaction.mti == "0200") {
    std::cout << "MTI is: FinancialRequest" << std::endl;
    }
    
    std::cout << "Parsing Result: Data FIeld 02 is " << parsed_transaction.data_fields.at(2U) << std::endl;



    // Validation


    auto validation_rules = LoadValidationRules("config/validation_rules.json");

    auto is_valid_transaction = ValidateTransaction(parsed_transaction, validation_rules);

    if(!is_valid_transaction)
    {
        std::cout << "ValidateTransaction: Transaction is not valid!" << std::endl;
    } 
    else
    {
        std::cout << "ValidateTransaction: Transaction is valid!" << std::endl;
    }


    // Route to Bank and receive


    auto routing_adresses = LoadRoutingAdresses("config/routing.json");

    const auto& client_data = RouteTransaction(parsed_transaction, routing_adresses);

    if (client_data.Error){
        std::cerr << "Main.cpp: Could not start Routing TCP client" << std::endl;
    }

    SendMessageToServer(client_data.ClientSocket, response);

    const auto rcvd_msg_from_bank = ReceiveFromServer(client_data.ClientSocket);




    // Return the message back

    SendMessageToClient(accepted_socket, rcvd_msg_from_bank);



    

    // Close sockets
    close(accepted_socket);
    close(server_socket);
    close(client_data.ClientSocket);

    return 0;
}