#include "merchant_simulator.h"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>


int startTCPClient()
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

    constexpr char payload[] = "0100723C6001008080001042424242424242420000000000000030001119095241123456085336081622121234099906123456e3c5d9d4c9c4f0f10840"; 
    uint16_t length = 122;
    uint16_t networkLength = htons(length);
    char iso_8583_message[200];
    std::memcpy(iso_8583_message, &networkLength, 2); // copy raw memory bytes into first 2 bytes of the message
    std::memcpy(iso_8583_message +2, payload, length);

    send(client_socket, iso_8583_message, sizeof(iso_8583_message), 0);

    // Receive data from the server
    char buffer[1024] = {0};
    recv(client_socket, buffer, sizeof(buffer), 0);
    std::cout << "Merchant Simulator: Server response: "<< buffer << "\n";

    // Close socket
    close(client_socket);

    return 0;
}