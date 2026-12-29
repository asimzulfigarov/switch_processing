#ifndef TRANSACTION_PROCESSOR_H
#define TRANSACTION_PROCESSOR_H

#include "transaction/transaction_validator.h"
#include "networking/tcp_client.h"
#include "iso8583/field_definition.h"


ClientData ProcessTransaction(const ValidationRules& validation_rules, const Message& merchant_request, const std::string merchant_request_frame, int accepted_socket, const FieldRegistry& field_registry);


#endif //TRANSACTION_PROCESSOR_H