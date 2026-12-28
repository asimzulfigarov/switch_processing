#include <iostream>

#include "networking/tcp_server.h"

#include <unistd.h>

int main(){

    std::cout << "Merchant simulator start" << std::endl;

    auto [message, accepted_socket, server_socket, error] = StartTCPServer(8080);
    if (error != 0) {
        return error;
    }

    if (message.size() >= 2) {
        std::cout << "Bank received: " << message.substr(2) << '\n';
    }

    close(accepted_socket);
    close(server_socket);
    
    return 0;
}