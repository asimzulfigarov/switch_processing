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


int StartTCPClient(const std::string& payload)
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


    auto payload_data = AddLengthPrefix(payload.data());

    send(client_socket, payload_data.message, 2 + payload_data.length, 0);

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