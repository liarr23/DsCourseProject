#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include "TicketSystem.h"
#include <cmath>
#include <iostream>

int main() {
    TicketSystem sys;
    std::vector<std::string> names{"A", "B", "C", "D"}, saved;
    std::vector<OrderRecord> orders;
    SegmentTree tree;
    int capacity = 0, remain = -1;
    RangeStats s{};
    double load = -1;
    auto seats = [&](const char* action, std::vector<int> expected) {
        std::vector<int> actual;
        if (sys.getAllSegmentSeats(actual) != OK) return false;
        std::cout << action << " | 各相邻区间余票";
        for (int count : actual) std::cout << ' ' << count;
        std::cout << std::endl;
        return actual == expected;
    };
    assert(sys.adjustCapacity(1) == ERR_INVALID);
    assert(sys.initLine({"A"}, 3) == ERR_INVALID);
    assert(sys.initLine(names, 0) == ERR_INVALID);
    std::cout << "拒绝无效的初始化参数和初始化前的调容请求\n";
    assert(sys.initLine(names, 5) == OK && seats("初始化线路 A-B-C-D", {5, 5, 5}));
    assert(sys.queryRemain(-1, 2, remain) == ERR_RANGE);
    assert(sys.buyTicket(1, 1, 1) == ERR_RANGE);
    assert(sys.refundTicket(3, 1, 1) == ERR_RANGE);
    assert(sys.getSectionStats(0, 4, s, load) == ERR_RANGE);
    assert(sys.buyTicket(0, 1, 0) == ERR_INVALID);
    assert(sys.refundTicket(1, 2, -1) == ERR_INVALID);
    std::cout << "拒绝无效的站点区间和票数\n";
    assert(sys.buyTicket(0, 2, 3) == OK && seats("A-C 购票 3 张", {2, 2, 5}));
    assert(sys.buyTicket(1, 3, 2) == OK && seats("B-D 购票 2 张", {2, 0, 3}));
    assert(sys.queryRemain(0, 3, remain) == OK && remain == 0);
    std::cout << "A-D 余票 " << remain << " 张\n";
    assert(sys.queryRemain(2, 3, remain) == OK && remain == 3);
    std::cout << "C-D 余票 " << remain << " 张\n";
    assert(sys.buyTicket(0, 3, 1) == ERR_NO_TICKET);
    assert(sys.refundTicket(1, 3, 3) == ERR_INVALID);
    std::cout << "拒绝超售和超额退票请求\n";
    assert(sys.adjustCapacity(-1) == ERR_INVALID && seats("拒绝减少 1 个座位", {2, 0, 3}));
    assert(sys.refundTicket(1, 3, 1) == OK && seats("B-D 退票 1 张", {2, 1, 4}));
    assert(sys.getSectionStats(0, 3, s, load) == OK);
    assert(s.sumVal == 7 && s.minVal == 1 && s.maxVal == 4);
    assert(std::abs(load - 8.0 / 15) < 1e-9);
    std::cout << "A-D 各区间余票合计=" << s.sumVal << "，最少=" << s.minVal
              << "，最多=" << s.maxVal << "，上座率=" << load * 100 << "%\n";
    assert(sys.adjustCapacity(-1) == OK && seats("全线减少 1 个座位", {1, 0, 3}));
    assert(sys.adjustCapacity(2) == OK && seats("全线增加 2 个座位", {3, 2, 5}));
    assert(sys.getAll(orders, tree, saved, capacity) == OK);
    assert(saved == names && capacity == 6 && tree.size() == 3);
    assert(orders.size() == 3);
    std::cout << "导出数据 | 站点数=" << saved.size() << "，座位容量=" << capacity
              << "，区间数=" << tree.size() << "，订单数=" << orders.size() << "\n";
    const OrderRecord expected[] = {{0,0,2,3,1}, {1,1,3,2,1}, {2,1,3,1,0}};
    for (int i = 0; i < 3; ++i) {
        const auto &a = orders[i], &b = expected[i];
        assert(a.orderId == b.orderId && a.type == b.type && a.count == b.count);
        assert(a.fromStation == b.fromStation && a.toStation == b.toStation);
        std::cout << "订单 #" << a.orderId << (a.type == 1 ? " 购票 " : " 退票 ")
                  << saved[a.fromStation] << '-' << saved[a.toStation]
                  << " " << a.count << " 张\n";
    }
    assert(sys.initLine({"X", "Y"}, 2) == OK && seats("重置线路为 X-Y", {2}));
    assert(sys.getAll(orders, tree, saved, capacity) == OK && orders.empty());
    std::cout << "重置后的订单数=" << orders.size() << "\n";
    assert(sys.adjustCapacity(-2) == OK);
    assert(sys.getSectionStats(0, 1, s, load) == OK && load == 0 && s.sumVal == 0);
    std::cout << "X-Y 容量为零时的余票=" << s.sumVal
              << "，上座率=" << load * 100 << "%\n";
}
