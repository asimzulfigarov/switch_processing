#include <iostream>


#include "networking/tcp_server.h"
#include "networking/tcp_client.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h" 
#include "iso8583/field_definition.h"
#include "transaction/transaction_validator.h"
#include "transaction/transaction_processor.h"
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

    const auto& parsed_message = Parse(response, field_registry);

    std::cout << "Message length is: " << parsed_message.length << std::endl;

    if(parsed_message.mti == "0100"){
        std::cout << "MTI is: " << "AuthorizationRequest" << std::endl;
    }
    else if (parsed_message.mti == "0200") {
    std::cout << "MTI is: FinancialRequest" << std::endl;
    }
    
    std::cout << "Parsing Result: Data FIeld 02 is " << parsed_message.data_fields.at(2U) << std::endl;



    // Process transaction

    auto validation_rules = LoadValidationRules("config/validation_rules.json");

    auto client_data = ProcessTransaction(validation_rules, parsed_message, response, accepted_socket);

    if(client_data.Error)
    {
        std::cout << "Main.cpp: Process Transaction failed" << std::endl;
    }




   





    // Close sockets
    close(accepted_socket);
    close(server_socket);
    close(client_data.ClientSocket);

    return 0;
}