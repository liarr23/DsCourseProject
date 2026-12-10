#pragma once
#include"DomainInfo.h"

struct TreeNode
{
    char label[64];//该层域名
    bool isValid;//叶子节点为true
    DomainInfo info;//叶子节点才存具体域名信息
    TreeNode * firstChild;
    TreeNode * nextSibling;//兄弟结点，同一层域名级
};