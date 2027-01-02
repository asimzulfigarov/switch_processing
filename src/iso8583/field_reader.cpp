#include "iso8583/field_reader.h"

#include <arpa/inet.h>

#include <cstring>

std::uint16_t  WriteDataField(const FieldRegistry& field_registry, const std::string& data_message, uint16_t field_id, std::unordered_map<std::uint16_t, std::string>& parsed_data_fields)
{
    auto [len_type, max_len] = field_registry.at(field_id);

    if(len_type)
    {
        max_len = std::stoi(data_message.substr(0, len_type), nullptr, 10);
    }
    
    parsed_data_fields[field_id] = data_message.substr(len_type, max_len);

    return len_type + max_len;
}


std::unordered_map<std::uint16_t, std::string> ReadBitmapField(const std::bitset<64>& bites, const MessageForDataFields& msg_for_data, const FieldRegistry& field_registry)
{
    uint16_t field_id{2U};
    uint16_t bitmap_length{64U};

    if(bites[63])
    {
        bitmap_length = 128U;
    }

    auto bites_str = bites.to_string();

    if (bites[63]) {
        const auto secondary = std::stoull(
            msg_for_data.message.substr(2 + 4 + 16, 16), nullptr, 16);
        bites_str += std::bitset<64>(secondary).to_string();
    }
    
    std::unordered_map<std::uint16_t, std::string> parsed_data_fields; 

    uint16_t bitmap_offset = bitmap_length/4;
    constexpr uint16_t kMtiOffset{4};
    uint16_t header_offset = 2 + bitmap_offset + kMtiOffset;
    uint16_t data_length = msg_for_data.length - bitmap_offset - kMtiOffset; // not really needed

    std::string data_message = msg_for_data.message.substr(header_offset, data_length);


    uint16_t current_len_offset{0};

    for (size_t i = 1; i < bites_str.size(); i++)
    {
        if(bites_str[i] != '0'){
            current_len_offset = WriteDataField(field_registry, data_message, field_id, parsed_data_fields);
            data_message = data_message.substr(current_len_offset);
        }
        field_id++;
    }
    
    return parsed_data_fields;
}
