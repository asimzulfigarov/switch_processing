#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <string>  
#include <cstdint>

struct ServerData{
    int AcceptedSocket;
    int Error;
};

int StartTCPServer(std::uint16_t port_number);

ServerData ListenToConnections(int server_socket, std::uint16_t port_number);

std::string ReceiveMessage(int accepted_socket);

void SendMessageToClient(int server_socket, const std::string& message);

#endif //TCP_SERVER_H