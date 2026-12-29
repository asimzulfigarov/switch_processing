#include "networking/tcp_client.h"

#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>


#include <iostream>



ClientData StartTCPClient(std::uint16_t port_number)
{   
    // Create a socket
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        std::cerr << "StartTCPClient: Error creating client socket\n";
        return {0, 1}; 
    }

    // Connect to a server
    sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(port_number);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(client_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1)
    {
        std::cerr << "StartTCPClient: Error connecting to server\n";
        close(client_socket);
        return {0, 2};
    }

    //

    // Receive data from the server
    

    // // Close socket
    // close(client_socket);

    return {client_socket, 0};
}


void SendMessageToServer(int client_socket, const std::string& message)
{
    send(client_socket, message.data(), message.size(), 0);
}

std::string ReceiveFromServer(int client_socket)
{
    char buffer[1024] = {0};
    const auto received_length = recv(client_socket, buffer, sizeof(buffer), 0);
    if (received_length <= 0) {
        return {};
    }

    std::cout << "StartTCPClient: Server response: "
          << std::string(buffer + 2, received_length - 2) << '\n';

    return std::string(buffer, received_length);
}

