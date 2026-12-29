#ifndef RESPONSE_HANDLER_H
#define RESPONSE_HANDLER_H

#include "transaction/transaction.h"
#include "iso8583/message.h"

void HandleResponse(Transaction& transaction, const Message& message);


#endif //RESPONSE_HANDLER_H