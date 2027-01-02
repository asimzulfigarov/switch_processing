#include "merchant_simulator.h"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>


Payload AddLengthPrefix(const char* payload)
{
    Payload result{};
    uint16_t length = std::strlen(payload);
    uint16_t networkLength = htons(length);
    result.length = length;
    std::memcpy(result.message, &networkLength, 2); // copy raw memory bytes into first 2 bytes of the message
    std::memcpy(result.message +2, payload, length);

    return result;
}


int StartTCPClient()
{   
    // Create a socket
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        std::cerr << "Merchant Simulator: Error creating client socket\n";
        return 1; 
    }

    // Connect to a server
    sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(12345);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1)
    {
        std::cerr << "Merchant Simulator: Error connecting to server\n";
        close(client_socket);
        return 2;
    }

    constexpr char payload[] =
    "0200"
    "723C040001C08008"          // Primary bitmap
    "16" "1234567890123456"     // DE2
    "000000"                    // DE3
    "000000001000"              // DE4
    "1227123456"                // DE7
    "123456"                    // DE11
    "123456"                    // DE12
    "1227"                      // DE13
    "2912"                      // DE14: expiry
    "012"                       // DE22: POS entry mode
    "000"                       // DE40
    "TERM0001"                  // DE41
    "MERCHANT0000001"           // DE42: merchant ID
    "840"                       // DE49
    "003" "000";                // DE61


    std::string reversal_payload =
    "0400"
    "F23C040001C08038"                  // Primary bitmap
    "0000004000000000"                  // Secondary bitmap: DE90
    "16" "1234567890123456"             // DE2
    "000000"                            // DE3
    "000000001000"                      // DE4
    "1227123500"                        // DE7
    "123457"                            // DE11: reversal's own STAN
    "123500"                            // DE12
    "1227"                              // DE13
    "2912"                              // DE14
    "012"                               // DE22
    "000"                               // DE40
    "TERM0001"                          // DE41
    "MERCHANT0000001"                   // DE42
    "840"                               // DE49
    "003" "000"                         // DE59
    "003" "207"                         // DE60: cancellation
    "003" "000"                         // DE61
    "0200" "123456"                     // DE90: original MTI and STAN
    "261227" "123456"                   // Original date and time
    "000000" "000000" "000000" "00";    // Remaining 20 digits


    auto payload_1 = AddLengthPrefix(payload);
    auto reversal_payload_1 = AddLengthPrefix(reversal_payload.data());

    send(client_socket, payload_1.message, 2 + payload_1.length, 0);
    send(client_socket, reversal_payload_1.message, 2 + reversal_payload_1.length, 0);

    // Receive data from the server
    for (int i = 0; i < 2; ++i) {
        uint16_t network_length;
        if (recv(client_socket, &network_length, 2, MSG_WAITALL) != 2) {
            close(client_socket);
            return 3;
        }

        std::string response(ntohs(network_length), '\0');
        if (recv(client_socket, response.data(), response.size(), MSG_WAITALL)
            != static_cast<ssize_t>(response.size())) {
            close(client_socket);
            return 3;
        }

        std::cout << "Merchant received: " << response << '\n';
    }
    
    // Close socket
    close(client_socket);

    return 0;
}