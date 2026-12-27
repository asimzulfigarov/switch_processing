#include <iostream>

#include <tuple>
#include <string>

#include "networking/tcp_server.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h" 
#include "iso8583/field_definition.h"

int main(){

    std::cout << "Program start" << std::endl;

    auto field_registry = LoadFieldRegistry("src/iso8583/data_elements.json");

    auto [response, error] = StartTCPServer();

    const auto& parse_result = Parse(response, field_registry);

    std::cout << "Message length is: " << parse_result.length << std::endl;

    if(parse_result.mti == Mti::AuthorizationRequest){
        std::cout << "MTI is: " << "AuthorizationRequest" << std::endl;
    }
    

    return 0;
}