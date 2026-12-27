#include <iostream>

#include <tuple>
#include <string>

#include "networking/tcp_server.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h"  

int main(){

    std::cout << "Program start" << std::endl;

    auto [response, error] = StartTCPServer();

    const auto& parse_result = Parse(response);

    std::cout << "Message length is: " << parse_result.length << std::endl;

    return 0;
}