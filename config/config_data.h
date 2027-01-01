#ifndef VALIDATION_RULES_H
#define VALIDATION_RULES_H

#include "transaction/transaction_validator.h"
#include "iso8583/field_definition.h"
#include <pqxx/pqxx>

struct Config{
    pqxx::connection& Database;
    const ::FieldRegistry& FieldRegistry;
    const ::ValidationRules& ValidationRules;
    std::uint16_t PortNumber = 0;
    int ServerSocket = 0;
};

#endif //VALIDATION_RULES_H

