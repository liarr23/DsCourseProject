#include<iostream>
#include"DomainTree.h"
#include"../common/String.h"
#include"../member2_query/DomainOperator.h"
using namespace std;

void search(DomainTree*root,DomainOperator*op)
{
    cout << "please input the domain you want to search\n";
        char search[257];
        cin >> search;
        DomainInfo info1;
        Status res=op->findInTree(*root,search,info1);
        if(res==ERR_NOT_FOUND)
        {
            cout << "this domain is not found\n";
            return;
        }
        cout << info1.ip << "\n";
        cout << info1.fullDomain << "\n";
        cout << "\n\n";
        return;
}

void tldList(DomainTree*root)
{
    cout << "please input the tld\n";
    char tld[258];
    cin >> tld;
    int maxCap=256;
    int outCount=0;
    DomainInfo outArr[maxCap];
    Status res=root->listByTLD(tld,outArr,maxCap,outCount);
    if(res==ERR_NOT_FOUND)
    {
        cout << "this tld is not found\n";
        cout << "\n\n";
        return;
    }
    for(int i=0;i<outCount;i++)
    {
        cout << outArr[i].fullDomain << "\n";
    }
    cout << "\n\n";
    return;
}

void printAll(DomainTree* root)
{
    int maxCap=256;
    int outCount=0;
    DomainInfo outArr[maxCap];
    root->getAll(outArr,maxCap,outCount);
    if(outCount==0)
    {
        cout << "this domaintree is empty\n\n\n";
        return;
    }
    for(int i=0;i<outCount;i++)
    {
        cout << outArr[i].fullDomain << "\n";
    }
    cout << "\n\n";
    return;
}

Status res;

int main()
{
    int n;
    cout << "please input the number of domain strings\n";
    cin >> n;
    DomainTree *root=new(DomainTree);
    DomainOperator *op=new(DomainOperator);
    while(n--)
    {
        char domain[257];
        cout << "please input the doamin string\n";
        cin >> domain;
        DomainInfo info;
        info.category[0]='\0';
        strCopy(info.fullDomain,domain);
        info.hitCount=0;
        info.ip[0]='0';
        info.ip[1]='\0';
        res=root->insertDomain(info);
        if(res==ERR_EXISTS)
        {
            cout << "the domain has existed\n";
        }
    }
    cout << "complete inserting\n";
    while(1)
    {
        cout << "1.search\n2.list by ltd\n3.print all domain\n4.esc\nplease input your choice\n";
        int choice;
        cin >> choice;
        if(choice==1)
        {
            search(root,op);
        }
        else if(choice ==2)
        {
            tldList(root);
        }
        else if(choice==3)
        {
            printAll(root);
        }
        else if(choice==4)
        {
            return 0;
        }
        else
        {
            cout << "invalid input\n";
        }
    }
}