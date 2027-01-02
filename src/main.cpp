#include <iostream>


#include "networking/tcp_server.h"
#include "networking/tcp_client.h"
#include "networking/connection_manager.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h" 
#include "iso8583/field_definition.h"
#include "transaction/transaction_validator.h"
#include "transaction/transaction_processor.h"
#include "routing/router.h"
#include "config/config_data.h"
#include "concurrency/task_queue.h"

#include <pqxx/pqxx>

#include <unistd.h>
#include <string>
#include <thread>
#include <queue>



int main(){

    std::cout << "Program start" << std::endl;

///////////////////////////////// Configuration  /////////////////////////////////

        // Load Field Registry 
        auto field_registry = LoadFieldRegistry("config/data_elements.json");

        // Load validation rules 
        auto validation_rules = LoadValidationRules("config/validation_rules.json");
        
        // Create config
        Config config{field_registry, validation_rules};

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
    
 // Connect to database
    pqxx::connection db{
    "host=127.0.0.1 port=5433 dbname=payment_switch user=payment_user"
    };
    std::cout << "Connected to PostgreSQL database: " << db.dbname() << '\n';
    config.Database = &db;

        
    std::unordered_map<std::uint64_t, int> connections; 
    std::queue<MerchantRequest> requests;
    std::thread network_worker(HandleMerchant, std::ref(connections), std::ref(config));

    network_worker.join();
    

    

    // Close merchant sockets sockets
    for (const auto& [key, value] : connections) {
        close(value);
    }
    
    // Close server socket
    close(config.ServerSocket);

    return 0;
}