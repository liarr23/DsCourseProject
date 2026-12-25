#include"SegmentTree.h"
#include<iostream>
#include<cstdlib>
#include<ctime>
#define MAXSEAT 200

using namespace std;

void show(SegmentTree *root,int num)
{
    RangeStats ans;
    cout << "data of tree: ";
    for(int i=0;i<num;i++)
    {
        root->rangeQuery(i,i,ans);
        cout << ans.minVal << " ";
    }
    root->rangeQuery(0,num-1,ans);
    cout << "\nmin= " << ans.minVal << " max=" << ans.maxVal << " sum= " << ans.sumVal << "\n\n";
}

void autoRun(SegmentTree *root,int num)
{
    int pos=rand()%num;
    int newVal=rand()%MAXSEAT;
    RangeStats ans;
    root->rangeQuery(pos,pos,ans);
    cout << "auto change the node"<< pos<< " from " << ans.maxVal << " to "<< newVal << "\n";
    root->pointUpdate(pos,newVal);
    show(root,num);
}

int main()
{
    srand(time(nullptr));
    SegmentTree root;
    vector<int>initData;
    int num;
    cout << "please input the number of node:\n";
    if(!(cin >> num)||num<=0)
    {
        return 1;
    }
    cout << "please input " << num << " datas:\n";
    for(int i=0;i<num;i++)
    {
        int data;
        if(!(cin >> data))
        {
            return 1;
        }
        initData.push_back(data);
    }
    root.build(initData);
    show(&root,num);
    while(1)
    {
        char op;
        cout << "p:random update | a: range add | q: quit\n";
        if(!(cin >> op))
        {
            return 1;
        }
        if(op=='q')
        {
            break;
        }
        else if(op=='p')
        {
            autoRun(&root,num);
        }
        else if(op=='a')
        {
            int left,right,addVal;
            cout << "please input left & right & addVal:\n";
            if(!(cin >> left >> right >> addVal))
            {
                return 1;
            }
            if(root.rangeAdd(left,right,addVal)!=OK)
            {
                cout << "invalid range\n";
                continue;
            }
            show(&root,num);
        }
    }
    return 0;
}