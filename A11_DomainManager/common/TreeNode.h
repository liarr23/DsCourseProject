#pragma once
#include"DomainInfo.h"

struct TreeNode
{
    char label[64];
    bool isValid;
    DomainInfo info;
    TreeNode * firstChild;
    TreeNode * nextSibling;
};