#ifndef COMMON_H
#define COMMON_H
#include <string>
#include <vector>

enum class Status
{
    OK,
    ERR_INVALID,
    ERR_EXISTS,
    ERR_NOT_FOUND,
    ERR_IO
};

struct DomainInfo
{
    std::string fullDomain;
    std::string category;
    std::string ip;
    int hitCount = 0;
};

#endif