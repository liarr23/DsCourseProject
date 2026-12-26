#pragma once
#include <windows.h>
#include "../common/DomainInfo.h"
#include "../common/Status.h"
#include "../common/TreeNode.h"
#include "../common/splitDomain.h"
#include "../member1_tree/DomainTree.h"
#include "../member2_query/DomainOperator.h"
#include "../member3_io_valid/DomainDataTool.h"

class DomainUI
{
private:
    DomainTree tree;
    DomainOperator oper;
    DomainDataTool tool;
    DomainInfo sortArr[512];
    int sortCnt = 0;
    int speedCnt = 0;
    double treeMs = 0.0;
    double binMs = 0.0;
    int scroll = 0;
    int curView = 0;
    bool loaded = false;

    void mainBody(const wchar_t* tip);
    void drawTreeView();
    void drawStatsView();
    void drawListView();
    void drawSpeedView();
    void drawCurrentView(const wchar_t* tip);

public:
    void drawStartUI();
    int startChoose(int& judgeflag);
    void chooseAndDeal(int& judgeflag);
    void run();
};
