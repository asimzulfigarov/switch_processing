#ifndef TASK_QUEUE_H
#define TASK_QUEUE_H

#include <queue>
#include <string>
#include <cstdint>


struct MerchantRequest
{
    std::uint64_t connection_id;
    std::string merchant_request_frame;
};

void SaveToQueue();

#endif //TASK_QUEUE_H