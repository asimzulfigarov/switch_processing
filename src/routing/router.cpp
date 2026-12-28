#include "routing/router.h"

#include <nlohmann/json.hpp>

#include <fstream>


RoutingAdressses LoadRoutingAdresses(const std::string& path)
{
    std::ifstream file(path);
    auto json = nlohmann::json::parse(file);

    std::unordered_map<std::string, std::uint16_t> routing_adresses;

    for (const auto& [key, rule] : json.items()) {
        routing_adresses.emplace(
                                    key, 
                                    rule.at("port_numer").get<std::uint16_t>());
    }

    return routing_adresses;
}

ClientData RouteTransaction(const Message& transaction, const RoutingAdressses& routing_adresses)
{
    const auto& port_number = routing_adresses.at(transaction.data_fields.at(2U).substr(0, 6));

    const auto& client_data = StartTCPClient(port_number);

    return client_data;
}