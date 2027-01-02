#ifndef CONNECTION_MANAGER_H
#define CONNECTION_MANAGER_H

#include "config/config_data.h"
#include "concurrency/task_queue.h"

#include <unordered_map>
#include <queue>

void HandleMerchant(std::unordered_map<std::uint64_t, int>& connections, std::queue<MerchantRequest>, Config& config);

#endif //CONNECTION_MANAGER_H