#include "iso8583/field_reader.h"



const std::unordered_map<FieldId, std::string>&  WriteDataField(const FieldRegistry& field_registry, const std::string& message,  uint16_t field_id, uint16_t bitmap_length)
{
    std::unordered_map<FieldId, std::string> data_field; 
    uint16_t bitmap_offset = bitmap_length/8;
    // std::string data_message = message.substr(bitmap_offset, )

    // auto [len_type, max_len] = field_registry.at(field_id);

    // if(len_type)
    // {
    //     for (size_t i = 0; i < len_type; i++)
    //     {
    //         /* code */
    //     }
        
    // }
}


const std::unordered_map<FieldId, std::string>& ReadBitmapField(const std::bitset<8>& bites, const std::string& message, const FieldRegistry& field_registry)
{
    uint16_t field_id{2U};
    uint16_t bitmap_length{64U};

    if(!bites[7])
    {
        bitmap_length = 128U;
    }

    for (size_t i = 1; i < bitmap_length; i++)
    {
        if(bites[i]){
            WriteDataField(field_registry, message, field_id, bitmap_length);
        }
        field_id++;
    }
    
}
