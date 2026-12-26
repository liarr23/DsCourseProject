#pragma once
#define NOMINMAX
#include <windows.h>
#include <string>
#include <vector>
#include "../common/State.h"
#include "../common/Type.h"
#include "../member2_ticket_sys/TicketSystem.h"
#include "../member3_io_bench/TicketBenchTool.h"

class TicketUI
{
private:
    TicketSystem sys;
    TicketBenchTool tool;
    BenchResult bench = { 0, 0, 0.0, 0.0 };
    RangeStats secStats = { 0, 0, 0 };
    double secRate = 0.0;
    std::string statLName;
    std::string statRName;
    bool loaded = false;

    void initDefaultData();
    void mainBody(const wchar_t* tip);
    void drawHeatmap();
    void drawSectionStats();
    void drawBenchChart();

public:
    void drawStartUI();
    int startChoose(int& judgeflag);
    void chooseAndDeal(int& judgeflag);
    void run();
};
