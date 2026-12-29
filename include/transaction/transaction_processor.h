#ifndef TRANSACTION_PROCESSOR_H
#define TRANSACTION_PROCESSOR_H

#include "transaction/transaction_validator.h"
#include "networking/tcp_client.h"


ClientData ProcessTransaction(const ValidationRules& validation_rules, const Message& parsed_message, const std::string& response, int accepted_socket);


#endif //TRANSACTION_PROCESSOR_H