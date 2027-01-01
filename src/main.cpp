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

///////////////////////////////// Configuration  /////////////////////////////////

        // Connect to database
        pqxx::connection db{
        "host=127.0.0.1 port=5433 dbname=payment_switch user=payment_user"
        };
        std::cout << "Connected to PostgreSQL database: " << db.dbname() << '\n';

        // Load Field Registry 
        auto field_registry = LoadFieldRegistry("config/data_elements.json");

        // Load validation rules 
        auto validation_rules = LoadValidationRules("config/validation_rules.json");
        
        // Create config
        Config config{db, field_registry, validation_rules};

        // Assign port number
        config.PortNumber = 12345;

        //Start TCP server
        int server_socket = StartTCPServer(12345);

        if (server_socket == -1)
        {
            std::cerr << "Main.cpp: Cannot start TCP server "  << std::endl;
            return 0;
        }
        config.ServerSocket = server_socket;

///////////////////////////////// Configuration  /////////////////////////////////




    for (size_t i = 0; i < 5; i++)
    {

        // Listen to connections
        auto [merchant_socket, error] = ListenToConnections(config.ServerSocket, config.PortNumber);
         if (error != 0) {
            std::cerr << "Main.cpp: ListenToConnections failed with errro code: "<< error  << std::endl;
            return error;
        }
        for (size_t i = 0; i < 5; i++)
        {
            // Receive message
            auto merchant_request_frame = ReceiveMessage(merchant_socket);
            if (merchant_request_frame.empty()) break;

            // Parsing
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
            auto bank_data = ProcessTransaction(merchant_request, merchant_request_frame, merchant_socket, config);
            if(bank_data.Error)
            {
                std::cout << "Main.cpp: Process Transaction failed" << std::endl;
            }

            // Close sockets
            close(bank_data.ClientSocket);
        }
        
        // Close sockets
        close(merchant_socket);
    }

    // Close sockets
    close(config.ServerSocket);

    return 0;
}