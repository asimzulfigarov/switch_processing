#ifndef ROUTER_H
#define ROUTER_H

#include "iso8583/message.h"
#include "networking/tcp_client.h"

#include <unordered_map>
#include <cstdint>

using RoutingAdressses = std::unordered_map<std::string, std::uint16_t>;

RoutingAdressses LoadRoutingAdresses(const std::string& path);

ClientData RouteTransaction(const Message& transaction, const RoutingAdressses& routing_adresses);


#endif //ROUTER_H