#include <iostream>


#include "networking/tcp_server.h"
#include "iso8583/message_parser.h"
#include "iso8583/message.h" 
#include "iso8583/field_definition.h"
#include "transaction/transaction_validator.h"


#include <tuple>
#include <string>



int main(){

    std::cout << "Program start" << std::endl;

    auto field_registry = LoadFieldRegistry("src/iso8583/data_elements.json");

    auto [response, error] = StartTCPServer();

    const auto& parse_result = Parse(response, field_registry);

    std::cout << "Message length is: " << parse_result.length << std::endl;

    if(parse_result.mti == "0100"){
        std::cout << "MTI is: " << "AuthorizationRequest" << std::endl;
    }
    else if (parse_result.mti == "0200") {
    std::cout << "MTI is: FinancialRequest" << std::endl;
    }
    
    std::cout << "Parsing Result: Data FIeld 02 is " << parse_result.data_fields.at(2U) << std::endl;

    auto validation_rules = LoadValidationRules("src/transaction/validation_rules.json");

    auto is_valid_transaction = ValidateTransaction(parse_result, validation_rules);

    if(!is_valid_transaction)
    {
        std::cout << "ValidateTransaction: Transaction is not valid!" << std::endl;
    } 
    else
    {
        std::cout << "ValidateTransaction: Transaction is valid!" << std::endl;
    }
    
    return 0;
}