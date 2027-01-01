#include <iostream>

#include "networking/tcp_server.h"

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <cstring>

int main(){

    std::cout << "Bank simulator start" << std::endl;

    int server_socket = StartTCPServer(8080);
    if (server_socket == -1) return 1;

     constexpr char payload[] =
    "0210"              // Financial response
    "323A00010A808000"  // Bitmap for the response fields below
    "000000"            // DE3: same processing code
    "000000001000"      // DE4: same amount
    "1227123456"        // DE7: transmission date and time
    "123456"            // DE11: same trace number as the request
    "123456"            // DE12: local time
    "1227"              // DE13: local date
    "1228"              // DE15: example settlement date
    "06" "123456"       // DE32: acquiring institution ID
    "000000123456"      // DE37: same retrieval reference
    "00"                // DE39: approved
    "TERM0001"          // DE41: terminal ID
    "840";              // DE49: currency

   while (true) {
        auto [accepted_socket, error] = ListenToConnections(server_socket, 8080);
        if (error != 0) return error;

        const auto message = ReceiveMessage(accepted_socket);
        if (message.size() < 6) {
            close(accepted_socket);
            continue;
        }

        std::cout << "Bank received: " << message.substr(2) << '\n';

        std::string response = payload;
        if (message.substr(2, 4) == "0400")
            response.replace(0, 4, "0410");

        const auto length = htons(static_cast<uint16_t>(response.size()));
        std::string frame(reinterpret_cast<const char*>(&length), sizeof(length));
        frame += response;

        SendMessageToClient(accepted_socket, frame);
        close(accepted_socket);
    }
    
    return 0;
}