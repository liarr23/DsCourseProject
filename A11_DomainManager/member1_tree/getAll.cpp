#include"DomainTree.h"

void DomainTree::getInfo(TreeNode*root,DomainInfo*outArr,int&maxCap,int&outCount)
{
    if(root==nullptr||outCount>=maxCap)
    {
        return;
    }
    if(root->isValid==true)
    {
        outArr[outCount++]=root->info;    
    }
    getInfo(root->firstChild,outArr,maxCap,outCount);
    getInfo(root->nextSibling,outArr,maxCap,outCount);
}

void DomainTree::getAll(DomainInfo* outArr,int maxCap,int &outCount)
{
    outCount=0;
    getInfo(root,outArr,maxCap,outCount);    
}