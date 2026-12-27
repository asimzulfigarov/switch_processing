#ifndef TRANSACTION_VALIDATOR_H
#define TRANSACTION_VALIDATOR_H


#include "iso8583/message.h"

#include <unordered_map>
#include <vector>
#include <cstdint>
#include <string>

using ValidationRules = std::unordered_map<std::string, std::vector<std::uint16_t>>;

bool ValidateTransaction(const Message& transaction, const ValidationRules& validation_rules);

ValidationRules LoadValidationRules(const std::string& path);


#endif //TRANSACTION_VALIDATOR_H