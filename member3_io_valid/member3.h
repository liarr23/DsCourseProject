#ifndef MEMBER3_H
#define MEMBER3_H

#include "common.h"
#include <string>

class DomainTree;
namespace member3
{
    bool checkDomain();
    bool checkIP();
    Status loadFile();
    Status saveFile();
    Status generateRandom();
}

#endif