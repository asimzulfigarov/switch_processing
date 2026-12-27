#include "iso8583/field_definition.h"

#include <nlohmann/json.hpp>
#include <fstream>

FieldRegistry LoadFieldRegistry(const std::string& path) {
    std::ifstream file(path);
    auto json = nlohmann::json::parse(file);

    FieldRegistry registry;
    for (const auto& [key, rule] : json.items()) {
        int len_type = rule.at("len_type").get<int>();
        int max_len = rule.at("max_len").get<int>();
        registry.emplace(std::stoi(key), FieldDefinition{len_type, max_len});
    }
    return registry;
}