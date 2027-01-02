#include "concurrency/thread_pool.h"

#include "networking/tcp_server.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h"

#include <unistd.h>

// void WorkerLoop()
// {
    
//     // Parsing
//     const auto& merchant_request = Parse(merchant_request_frame, config.FieldRegistry);
//     std::cout << "Message length is: " << merchant_request.length << std::endl;
//     if(merchant_request.mti == "0100"){
//         std::cout << "MTI is: " << "AuthorizationRequest" << std::endl;
//     }
//     else if (merchant_request.mti == "0200") {
//     std::cout << "MTI is: FinancialRequest" << std::endl;
//     }
//     std::cout << "Parsing Result: Data FIeld 02 is " << merchant_request.data_fields.at(2U) << std::endl;

//     // Process transaction
//     auto bank_data = ProcessTransaction(merchant_request, merchant_request_frame, merchant_socket, config);
//     if(bank_data.Error)
//     {
//         std::cout << "Main.cpp: Process Transaction failed" << std::endl;
//     }

//     // Close sockets
//     close(bank_data.ClientSocket);
// }