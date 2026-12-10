#include"DomainTree.h"

void DomainTree::destroyTree(TreeNode*root)
{
    if(root==nullptr)
    {
        return;
    }
    destroyTree(root->firstChild);
    destroyTree(root->nextSibling);
    delete(root);
}