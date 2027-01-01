#include "transaction/transaction_validator.h"

#include "iso8583/field_definition.h"

#include <nlohmann/json.hpp>

#include <fstream>
#include <iostream>



ValidationRules LoadValidationRules(const std::string& path)
{
    std::ifstream file(path);
    auto json = nlohmann::json::parse(file);

    std::unordered_map<std::string, std::vector<std::uint16_t>> required_fields_by_mti;

    for (const auto& [key, rule] : json.items()) {
        required_fields_by_mti.emplace(
                                    key, 
                                    rule.at("required_fields").get<std::vector<std::uint16_t>>());
    }

    return required_fields_by_mti;
}

bool ValidateTransaction(const Message& transaction, const ValidationRules& validation_rules)
{
    if (validation_rules.find(transaction.mti) == validation_rules.cend())
    {
        std::cerr << "Transaction Validator: ValidateTransaction: validation rules for MTI: " << transaction.mti << " are missing\n";
    }

    for (const auto& e : validation_rules.at(transaction.mti)){
        if(transaction.data_fields.find(e) == transaction.data_fields.cend())
        {
            return false;
        }
    }
    return true;
}




