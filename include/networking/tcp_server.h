#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <string>  
#include <cstdint>

struct ServerData{
    std::string Message;
    int AcceptedSocket;
    int ServerSocket;
    int Error;
};

ServerData StartTCPServer(std::uint16_t port_number);

void SendMessageToClient(int server_socket, const std::string& message);

#endif //TCP_SERVER_H