#include "networking/connection_manager.h"

#include "networking/tcp_server.h"

#include "iso8583/field_definition.h"
#include "transaction/transaction_processor.h"


#include <cstddef>
#include <iostream>
#include <unistd.h>

void HandleMerchant(std::unordered_map<std::uint64_t, int>& connections, Config& config)
{
    
    // Listen to connections
    auto [merchant_socket, error] = ListenToConnections(config.ServerSocket, config.PortNumber);
    if (error != 0) {
        std::cerr << "Main.cpp: ListenToConnections failed with errro code: "<< error  << std::endl;
        return;
    }

    // Receive message
    auto merchant_request_frame = ReceiveMessage(merchant_socket);
    if (merchant_request_frame.empty()) return;

    static std::uint64_t next_connection_id = 1; 
    const auto connection_id = next_connection_id++;
    connections.emplace(connection_id, merchant_socket);


    
}