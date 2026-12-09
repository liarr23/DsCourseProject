#pragma once
#include"Status.h"

class DomainInfo
{
    private:
    char fullDomain[200];
    char category[20];
    char ip[20];
    int hitCount;
    Status insert(DomainInfo info);
    Status remove(char *fullDomain);
    Status update(char *fullDomain,DomainInfo newInfo);
    Status findInTree(char *fullDomain,DomainInfo outInfo);
    public:
    Status getAll(DomainInfo*outList);
};