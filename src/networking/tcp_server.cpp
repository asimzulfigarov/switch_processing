#include "networking/tcp_server.h"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>




ServerData StartTCPServer(std::uint16_t port_number)
{   
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        std::cerr << "Merchant Simulator: Error creating client socket\n";
        return {"", 1}; 
    }

    // Bind the socket
    sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port_number);
    server_address.sin_addr.s_addr = INADDR_ANY;  // Bind to any available interface

    // Allow the server to reuse its port after a restart.
    int reuse = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0){
        perror("setsockopt(SO_REUSEADDR) failed");
    }

    // Bind the socket
    if(bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1)
    {
        std::cerr << "TCP Server: Error binding socket \n";
        close(server_socket);
        return {"", 0, 0, 2};
    }

    // Listen to connections
    if (listen(server_socket, 5) == -1){
        std::cerr << "TCP Server: Error listening \n";
        close(server_socket);
        return {"", 0, 0, 3};
    }
    std::cout << "TCP Server: Server listening on port" << port_number << "\n";

    //Accept connections
    sockaddr_in client_address;
    socklen_t client_size = sizeof(client_address);

    int accepted_socket = 
        accept(server_socket, (struct sockaddr*)&client_address, &client_size);
    if(accepted_socket == -1)
    {
        std::cerr << "TCP Server: Error accepting connection \n";
        close(server_socket);
       return {"", 0, 0, 4};
    }
    std::cout << "TCP Server: Client connected \n";

    // Get client's IP address and port
    char client_IP[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_address.sin_addr), client_IP, INET_ADDRSTRLEN);
    int client_port = ntohs(client_address.sin_port);
    std::cout << "TCP Server: Accepted connection from " << client_IP << ":" << client_port
            << std::endl;

    // Receive data from the server
    char buffer[200] = {0};
    const auto received_length = recv(accepted_socket, buffer, sizeof(buffer), 0);

    std::string response(buffer, received_length);

    // // Send data to the client
    // const char *message = "TCP Server: to Client - server reponse";
    // send(accepted_socket, message, strlen(message), 0);

    return {response, accepted_socket, server_socket, 0};
}

void SendMessageToClient(int server_socket, const std::string& message)
{
    send(server_socket, message.data(), message.size(), 0);
}