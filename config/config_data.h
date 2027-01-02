#ifndef VALIDATION_RULES_H
#define VALIDATION_RULES_H

#include "transaction/transaction_validator.h"
#include "iso8583/field_definition.h"
#include <pqxx/pqxx>

struct Config{
    const ::FieldRegistry& FieldRegistry;
    const ::ValidationRules& ValidationRules;
    pqxx::connection* Database = nullptr; //should be session
    std::uint16_t PortNumber = 0;
    int ServerSocket = 0; //should be session
};

#endif //VALIDATION_RULES_H

