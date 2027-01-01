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
    "0200"                                      // MTI
    "7238400108A08014"                          // Primary bitmap
    "16" "1234567890123456"                     // DE2: PAN
    "000000"                                    // DE3: processing code
    "000000001000"                              // DE4: amount
    "1227123456"                                // DE7: transmission date and time
    "123456"                                    // DE11: trace number
    "123456"                                    // DE12: local time
    "1227"                                      // DE13: local date
    "5411"                                      // DE18: merchant type
    "06" "123456"                               // DE32: acquiring institution
    "000000123456"                              // DE37: retrieval reference
    "TERM0001"                                  // DE41: terminal ID
    "TEST STORE               BOSTON       US"  // DE43: exactly 40 characters
    "840"                                       // DE49: currency
    "006" "B00 00"                              // DE60: 6 characters
    "022" "4000000000000000" "000100";          // DE62: 22 characters

    std::string reversal_payload = payload;
    reversal_payload.replace(0, 4, "0400");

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