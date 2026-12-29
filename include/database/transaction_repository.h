#ifndef TRANSACTION_REPOSITORY_H
#define TRANSACTION_REPOSITORY_H



#include <map>
#include <string>

struct FieldDefinition {
    int len_type;
    int max_len;  // Maximum for variable fields, exact for fixed fields
};

using FieldRegistry = std::map<int, FieldDefinition>;

FieldRegistry LoadFieldRegistry(const std::string& path);

#endif //TRANSACTION_REPOSITORY_H