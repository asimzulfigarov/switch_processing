#include <iostream>


#include "networking/tcp_server.h"
#include "networking/tcp_client.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h" 
#include "iso8583/field_definition.h"
#include "transaction/transaction_validator.h"
#include "transaction/transaction_processor.h"
#include "routing/router.h"
#include "config/config_data.h"

#include <pqxx/pqxx>

#include <unistd.h>
#include <string>



int main(){

    std::cout << "Program start" << std::endl;

    // Connect to database

    pqxx::connection db{
    "host=127.0.0.1 port=5433 dbname=payment_switch user=payment_user"
    };
    std::cout << "Connected to PostgreSQL database: " << db.dbname() << '\n';


    // Parsing

    auto field_registry = LoadFieldRegistry("config/data_elements.json");

    auto [merchant_request_frame, merchant_socket, server_socket, error] = StartTCPServer(12345);

    if (error)
    {
        std::cerr << "Main.cpp: Cannot start TCP server Error code is " << error << std::endl;
    }

    const auto& merchant_request = Parse(merchant_request_frame, field_registry);

    std::cout << "Message length is: " << merchant_request.length << std::endl;

    if(merchant_request.mti == "0100"){
        std::cout << "MTI is: " << "AuthorizationRequest" << std::endl;
    }
    else if (merchant_request.mti == "0200") {
    std::cout << "MTI is: FinancialRequest" << std::endl;
    }
    
    std::cout << "Parsing Result: Data FIeld 02 is " << merchant_request.data_fields.at(2U) << std::endl;



    // Process transaction

    auto validation_rules = LoadValidationRules("config/validation_rules.json");
    Config config{db, field_registry, validation_rules};
    auto bank_data = ProcessTransaction(merchant_request, merchant_request_frame, merchant_socket, config);

    if(bank_data.Error)
    {
        std::cout << "Main.cpp: Process Transaction failed" << std::endl;
    }





    // Close sockets
    close(merchant_socket);
    close(server_socket);
    close(bank_data.ClientSocket);

    return 0;
}