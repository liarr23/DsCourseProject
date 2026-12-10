#include "DomainOperator.h"

#include <cstdlib>
#include <cstring>

DomainOperator::DomainOperator() {

}
DomainOperator::~DomainOperator() {

}

bool DomainOperator::equals(char* a,char* b) {
   while (*a==*b) {
       if (*a=='\0') {
           return true;
       }
       ++a;
       ++b;
   }
    return false;
}

TreeNode* DomainOperator::find(char* target,TreeNode* parent) {
    if (parent== nullptr) return nullptr;
    TreeNode* root = parent->firstChild;
    while (!DomainOperator::equals(root->label,target)) {
        root=root->nextSibling;
    }
    return root;
}
Status DomainOperator::removeDomain(DomainTree& tree,const char* fullDomain) {
    char** str=(char**)malloc(sizeof(char*));
    TreeNode* root=tree.getRoot();
    DomainOperator::remove(root,str);
    free(str);
    return Status::OK;
}
void DomainOperator::remove(TreeNode* parent,char** domain) {
    if (parent== nullptr) return;
    TreeNode* temp=DomainOperator::find(*domain,parent);
    remove(temp,++domain);
    if (temp->firstChild==nullptr) {
        delete temp;
    }
}
