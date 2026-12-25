#include"SegmentTree.h"

void SegmentTree::addRange(int treeIndex,int left,int right,int targetLeft,int targetRight,int addVal)
{
    if(targetLeft<=left&&right<=targetRight)//改用懒标记，提升运行效率
    {
        apply(treeIndex,left,right,addVal);
        return;
    }
    pushDown(treeIndex,left,right);
    int mid=(left+right)/2;
    if(targetLeft<=mid)//检测左右边界是否包裹mid
    {
        addRange(2*treeIndex,left,mid,targetLeft,targetRight,addVal);
    }
    if(targetRight>mid)
    {
        addRange(2*treeIndex+1,mid+1,right,targetLeft,targetRight,addVal);
    }
    pushUp(treeIndex);//从叶子节点回溯更新父亲节点值
}

State SegmentTree::rangeAdd(int targetLeft,int targetRight,int addVal)
{
    if((num==0)||(targetLeft<0||targetRight>=num)||(targetLeft>targetRight))
    {
        return ERR_RANGE;
    }
    int treeIdex=1;
    int left=0;
    int right=num-1;
    addRange(treeIdex,left,right,targetLeft,targetRight,addVal);
    return OK;
} 


void SegmentTree::apply(int treeIndex,int left,int right,int addVal)
{
    int len=right-left+1;
    segTree[treeIndex].minVal+=addVal;//更新区间信息
    segTree[treeIndex].maxVal+=addVal;
    segTree[treeIndex].sumVal+=len*addVal;
    if(len>1)//当非叶子节点时，累计需要增加的值
    {
        lazy[treeIndex]+=addVal;
    }
    return;
}


void SegmentTree::pushDown(int treeIndex,int left,int right)
{
    if(left==right||lazy[treeIndex]==0)//当懒标记未标记有待增加的值或者是叶子节点，终止向下更新
    {
        return;
    }
    int  mid=(left+right)/2;
    int addVal=lazy[treeIndex];//对左右线段孩子更新
    apply(2*treeIndex,left,mid,addVal);
    apply(2*treeIndex+1,mid+1,right,addVal);
    lazy[treeIndex]=0;//清空标记
}