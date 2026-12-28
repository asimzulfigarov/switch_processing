#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H

#include <cstdint>
#include <string>


struct ClientData{
    int ClientSocket;
    int Error;
};

ClientData StartTCPClient(std::uint16_t port_number);

void SendMessageToServer(int client_socket, const std::string& message);

std::string ReceiveFromServer(int client_socket);

#endif //TCP_CLIENT_H