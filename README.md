# 数据结构课程设计（B131000920）

## 1. 文件构成

```text
CourseProject/
├── README.md
├── docs/                       # 接口及开发文档
├── A11_DomainManager/          # A11：互联网域名信息管理系统
│   ├── common/                 # 公共数据类型、自定义字符串及域名拆分
│   ├── data/
│   │   └── domains.txt         # 域名数据文件
│   ├── member1_tree/           # DomainTree：域名树的构建、插入与遍历
│   │   └── test_m1.cpp         # 域名树交互自测（本地文件）
│   ├── member2_query/          # DomainOperator：查询、修改、删除与统计
│   │   └── test.cpp            # 域名操作自测
│   ├── member3_io_valid/       # DomainDataTool：校验、文件读写、排序与查找
│   │   └── test.cpp            # 域名数据处理自测
│   └── member4_ui_app/         # DomainUI：EasyX 界面与程序入口
│       ├── DomainUI.h
│       ├── DomainUI.cpp
│       └── main.cpp
└── B02_SegmentTree/            # B02：线段树及其应用
    ├── common/                 # 公共状态码、区间统计、订单及压测数据类型
    ├── data/
    │   ├── line.txt            # 线路及初始订单数据文件
    │   └── report.txt          # 统计报告
    ├── member1_segtree_adt/    # SegmentTree：带懒标记的线段树 ADT
    │   ├── SegmentTree.h
    │   ├── build.cpp
    │   ├── pointUpdate.cpp
    │   ├── pushUp.cpp
    │   ├── rangeAdd.cpp
    │   ├── rangeQuery.cpp
    │   ├── size.cpp
    │   └── test_b02_m1.cpp     # 线段树控制台测试入口
    ├── member2_ticket_sys/     # TicketSystem：高铁区间余票管理
    │   └── test.cpp            # 票务操作自测
    ├── member3_io_bench/       # TicketBenchTool：文件读写及性能测试
    │   └── test.cpp            # 订单读写与性能自测
    └── member4_ui_app/         # TicketUI：EasyX 界面与程序入口
        ├── TicketUI.h
        ├── TicketUI.cpp
        └── main.cpp
```

## 2. 编译环境

- Windows + MSYS2 UCRT64 / MinGW-w64（`g++`）
- C++17
- 图形界面程序需要与 MinGW-w64 架构匹配的 EasyX 库（`graphics.h`、`libeasyxw.a`）；控制台测试不需要 EasyX。

将 `g++` 加入 PATH 后，在仓库根目录打开 **PowerShell**，复制所需的完整代码块即可。每个代码块都可单独执行。编译图形界面时，若 EasyX 未安装在编译器的默认搜索路径中，请用 `-I` 和 `-L` 指定头文件和库目录。

成员 1～3 的自测程序在各自的模块目录中生成并运行。每个自测文件都有独立的 `main()`，编译时只选一个入口，避免与其他自测或图形界面的 `main.cpp` 重复。成员 4 使用各题的整组图形界面验证。

## 3. A11 编译与运行

### 3.1 整组图形界面程序（成员 4 自测）

```powershell
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE `
    A11_DomainManager/common/String.cpp `
    A11_DomainManager/common/splitDomain.cpp `
    A11_DomainManager/member1_tree/DomainTree.cpp `
    A11_DomainManager/member1_tree/destoryTree.cpp `
    A11_DomainManager/member1_tree/getAll.cpp `
    A11_DomainManager/member1_tree/getRoot.cpp `
    A11_DomainManager/member1_tree/insertDomain.cpp `
    A11_DomainManager/member1_tree/listByTLD.cpp `
    A11_DomainManager/member2_query/DomainOperator.cpp `
    A11_DomainManager/member2_query/findInTree.cpp `
    A11_DomainManager/member3_io_valid/checkDomain_checkIP.cpp `
    A11_DomainManager/member3_io_valid/DomainDataTool.cpp `
    A11_DomainManager/member3_io_valid/load_save.cpp `
    A11_DomainManager/member3_io_valid/search_sort.cpp `
    A11_DomainManager/member4_ui_app/DomainUI.cpp `
    A11_DomainManager/member4_ui_app/main.cpp `
    -o A11_DomainManager/member4_ui_app/a11_app.exe `
    -leasyxw -lgdi32 -lcomdlg32 -lole32 -lmsimg32 -lwinmm

Push-Location A11_DomainManager/member4_ui_app
.\a11_app.exe
Pop-Location
```

从 `A11_DomainManager/member4_ui_app` 运行。启动加载、手动加载和保存都使用 `../data/domains.txt`。

### 3.2 成员 1 自测：域名树

当前 `.gitignore` 忽略了 `test_m1.cpp`。从 Git 克隆项目后，需先将该文件放入 `A11_DomainManager/member1_tree/`。自测中的域名查询调用了成员 2 的 `DomainOperator`，因此也要编译该模块。

```powershell
Push-Location A11_DomainManager/member1_tree
g++ -std=c++17 -O2 `
    ../common/String.cpp ../common/splitDomain.cpp `
    DomainTree.cpp destoryTree.cpp getAll.cpp getRoot.cpp insertDomain.cpp listByTLD.cpp `
    ../member2_query/DomainOperator.cpp ../member2_query/findInTree.cpp `
    test_m1.cpp -o test_a11_m1.exe
if ($LASTEXITCODE -eq 0) { .\test_a11_m1.exe }
Pop-Location
```

先输入域名数量和对应的域名，再按菜单输入 `1` 查询、`2` 按顶级域名列出、`3` 显示全部或 `4` 退出。

### 3.3 成员 2 自测：域名查询、修改、统计与删除

```powershell
Push-Location A11_DomainManager/member2_query
g++ -std=c++17 -O2 `
    ../common/String.cpp ../common/splitDomain.cpp `
    ../member1_tree/DomainTree.cpp ../member1_tree/destoryTree.cpp `
    ../member1_tree/getAll.cpp ../member1_tree/getRoot.cpp `
    ../member1_tree/insertDomain.cpp ../member1_tree/listByTLD.cpp `
    DomainOperator.cpp findInTree.cpp test.cpp -o test_a11_m2.exe
if ($LASTEXITCODE -eq 0) { .\test_a11_m2.exe }
Pop-Location
```

所有断言通过后输出 `all is well`。

### 3.4 成员 3 自测：域名校验、文件读写、排序与查找

测试会在 `member3_io_valid` 中写入并删除 `domain.txt`，请先确认目录中没有需要保留的同名文件。

```powershell
Push-Location A11_DomainManager/member3_io_valid
g++ -std=c++17 -O2 `
    ../common/String.cpp ../common/splitDomain.cpp `
    ../member1_tree/DomainTree.cpp ../member1_tree/destoryTree.cpp `
    ../member1_tree/getAll.cpp ../member1_tree/getRoot.cpp `
    ../member1_tree/insertDomain.cpp ../member1_tree/listByTLD.cpp `
    ../member2_query/DomainOperator.cpp ../member2_query/findInTree.cpp `
    checkDomain_checkIP.cpp DomainDataTool.cpp load_save.cpp search_sort.cpp `
    test.cpp -o test_a11_m3.exe
if ($LASTEXITCODE -eq 0) { .\test_a11_m3.exe }
Pop-Location
```

查看最后一行是否输出“测试结束：全部通过”。

## 4. B02 编译与运行

### 4.1 整组图形界面程序（成员 4 自测）

```powershell
g++ -std=c++17 -O2 -DUNICODE -D_UNICODE `
    B02_SegmentTree/member1_segtree_adt/build.cpp `
    B02_SegmentTree/member1_segtree_adt/pointUpdate.cpp `
    B02_SegmentTree/member1_segtree_adt/pushUp.cpp `
    B02_SegmentTree/member1_segtree_adt/rangeAdd.cpp `
    B02_SegmentTree/member1_segtree_adt/rangeQuery.cpp `
    B02_SegmentTree/member1_segtree_adt/size.cpp `
    B02_SegmentTree/member2_ticket_sys/TicketSystem.cpp `
    B02_SegmentTree/member3_io_bench/load_save.cpp `
    B02_SegmentTree/member3_io_bench/TicketBenchTool.cpp `
    B02_SegmentTree/member4_ui_app/TicketUI.cpp `
    B02_SegmentTree/member4_ui_app/main.cpp `
    -o B02_SegmentTree/member4_ui_app/b02_app.exe `
    -leasyxw -lgdi32 -lcomdlg32 -lole32 -lmsimg32 -lwinmm

Push-Location B02_SegmentTree/member4_ui_app
.\b02_app.exe
Pop-Location
```

从 `B02_SegmentTree/member4_ui_app` 运行。启动和手动加载都读取 `../data/line.txt`，导出报告时追加写入 `../data/report.txt`。

### 4.2 成员 1 自测：线段树 ADT

```powershell
Push-Location B02_SegmentTree/member1_segtree_adt
g++ -std=c++17 -O2 `
    build.cpp pointUpdate.cpp pushUp.cpp rangeAdd.cpp rangeQuery.cpp size.cpp `
    test_b02_m1.cpp -o test_b02_m1.exe
if ($LASTEXITCODE -eq 0) { .\test_b02_m1.exe }
Pop-Location
```

先输入元素个数和各元素的初值。输入 `p` 随机修改一个元素，输入 `a` 后依次输入左端点、右端点和增量（下标从 0 开始，区间两端均包含），输入 `q` 退出。

### 4.3 成员 2 自测：购票、退票、余票与容量调整

```powershell
Push-Location B02_SegmentTree/member2_ticket_sys
g++ -std=c++17 -O2 `
    ../member1_segtree_adt/build.cpp ../member1_segtree_adt/pointUpdate.cpp `
    ../member1_segtree_adt/pushUp.cpp ../member1_segtree_adt/rangeAdd.cpp `
    ../member1_segtree_adt/rangeQuery.cpp ../member1_segtree_adt/size.cpp `
    TicketSystem.cpp test.cpp -o test_b02_m2.exe
if ($LASTEXITCODE -eq 0) { .\test_b02_m2.exe }
Pop-Location
```

所有断言通过后输出 `PASS member2: ticket lifecycle and boundaries`。

### 4.4 成员 3 自测：随机订单、文件读写与性能测试

测试会在 `member3_io_bench` 中覆盖写入 `tickets.txt`，并向 `stats.log` 追加统计结果。

```powershell
Push-Location B02_SegmentTree/member3_io_bench
g++ -std=c++17 -O2 `
    ../member1_segtree_adt/build.cpp ../member1_segtree_adt/pointUpdate.cpp `
    ../member1_segtree_adt/pushUp.cpp ../member1_segtree_adt/rangeAdd.cpp `
    ../member1_segtree_adt/rangeQuery.cpp ../member1_segtree_adt/size.cpp `
    ../member2_ticket_sys/TicketSystem.cpp `
    load_save.cpp TicketBenchTool.cpp test.cpp -o test_b02_m3.exe
if ($LASTEXITCODE -eq 0) { .\test_b02_m3.exe }
Pop-Location
```

检查 `saveFile`、`loadFile`、`runBenchmark` 和 `saveStatsReport` 的返回值是否均为 `0`。
