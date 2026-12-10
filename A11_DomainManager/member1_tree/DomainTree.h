#pragma once 
#include"TreeNode.h"

class DomainTree
{
    private:
    TreeNode* root;
    public:
    DomainTree();
    ~DomainTree();
    TreeNode* getRoot();
    Status listByTLD(const char *tld,DomainInfo* outArr,int maxCap);//输入tld（顶层域名）输出排序结果到outArr里，并且传入maxCap防止溢出
    Status getAll();
    Status insertDomain();
};