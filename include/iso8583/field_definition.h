#ifndef FIELD_DEFINITION_H
#define FIELD_DEFINITION_H



#include <map>
#include <string>

struct FieldDefinition {
    int len_type;
    int max_len;  // Maximum for variable fields, exact for fixed fields
};

using FieldRegistry = std::map<int, FieldDefinition>;

FieldRegistry LoadFieldRegistry(const std::string& path);

#endif //FIELD_DEFINITION_H