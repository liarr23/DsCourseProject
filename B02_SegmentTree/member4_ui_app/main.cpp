#include <iostream>
#include <graphics.h>
#include <conio.h>
#include "TicketUI.h"
using namespace std;

int main()
{
    TicketUI ui;
    int behaviorjudgeflag = 1;
    int& judgeflag = behaviorjudgeflag;

    while (true)
    {
        if (judgeflag == 1)
        {
            judgeflag = 0;
            ui.drawStartUI();
            int choice = ui.startChoose(judgeflag);
            if (choice == 0)
            {
                closegraph();
                return 0;
            }
        }
        else if (judgeflag == 2)
        {
            judgeflag = 0;
            ui.chooseAndDeal(judgeflag);
        }
    }
    return 0;
}
