#ifndef TRANSACTION_PROCESSOR_H
#define TRANSACTION_PROCESSOR_H

#include "networking/tcp_client.h"
#include "config/config_data.h"


ClientData ProcessTransaction(const Message& merchant_request, const std::string& merchant_request_frame, int accepted_socket, const Config& config);


#endif //TRANSACTION_PROCESSOR_H