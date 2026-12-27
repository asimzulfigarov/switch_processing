#ifndef FIELD_READER_H
#define FIELD_READER_H

#include "message.h"
#include "field_definition.h"

#include <unordered_map>
#include <string>
#include <bitset>

const std::unordered_map<FieldId, std::string>&  WriteDataField(const FieldRegistry& field_registry, const std::string& message, uint16_t field_id, uint16_t bitmap_length);

const std::unordered_map<FieldId, std::string>& ReadBitmapField(const std::bitset<8>& bites, const std::string& message, const FieldRegistry& field_registry);


#endif //FIELD_READER_H