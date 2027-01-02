#ifndef RESPONSE_HANDLER_H
#define RESPONSE_HANDLER_H

#include "transaction/transaction.h"
#include "iso8583/message.h"
#include "config/config_data.h"

std::uint64_t HandleRequest(Transaction& transaction, const Message& request, const Config& config);

void HandleResponse(Transaction& transaction, const Message& message, const Config& config);




#endif //RESPONSE_HANDLER_H