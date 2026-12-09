# A11《互联网域名信息管理系统》基础接口规范

> **协作原则**：
> 1. **禁用 STL 容器**（不使用 `vector` / `map` / `unordered_map` / `std::sort`），统一使用结构体数组和手写算法。
> 2. 全员使用大二课本基础数据结构（孩子兄弟链表、快速排序、折半查找），工作量 4 人 25% 均摊。
> 3. 每人只在自己目录写代码；`member1/2/3` 用纯标准 C++17（不引 EasyX），`member4` 负责 EasyX 界面组装。

---

## 一、公共约定（`common/`，组长维护）

### 1. 基础数据结构：`DomainInfo`（`common/DomainInfo.h`）
- `fullDomain`（`char[256]`）：完整域名，统一小写，如 `www.neu.edu.cn`
- `category`（`char[64]`）：分类，如 `教育` / `商业`
- `ip`（`char[20]`）：IPv4 地址，非叶节点可为空
- `hitCount`（`int`）：查询次数（用于统计与排序）

### 2. 树节点结构：`TreeNode`（`common/TreeNode.h`）
放在 `common/` 中供 Member 1 与 Member 2 共同操作同一棵孩子兄弟链表：
- `label`（`char[64]`）：当前层单段名称（如 `cn`、`edu`、`neu`、`www`）
- `isValid`（`bool`）：是否为有效域名节点（区分中间过渡节点）
- `info`（`DomainInfo`）：有效域名对应的记录信息
- `firstChild`（`TreeNode*`）：长子指针（向下走一层）
- `nextSibling`（`TreeNode*`）：右兄弟指针（同层向右找兄弟）

### 3. 统一返回码：`Status`（`common/Status.h`）
- `OK`：成功
- `ERR_INVALID`：域名或 IP 格式非法
- `ERR_EXISTS`：域名已存在
- `ERR_NOT_FOUND`：未找到
- `ERR_IO`：文件读写失败

### 4. 数据文件格式（UTF-8 文本/CSV）
每行一条记录：`fullDomain,category,ip,hitCount`

---

## 二、各成员最基础接口（4 人 25% 均摊）

### Member 1（谢哲贤）`member1_tree/` — 建树、插入、分类与遍历导出
- `initTree()` / `destroyTree(root)`：创建虚拟根节点、递归释放整棵树（防内存泄漏）
- `insertDomain(root, info)`：按 `.` 从右往左拆域名并插入孩子兄弟链表 → 返回 `Status`
- `listByTLD(root, tld, outArr, maxCap, outCount)`：按顶层域分类（如 `cn`、`com`）导出该类下的全部域名 → 返回 `Status`
- `getAll(root, outArr, maxCap, outCount)`：先序遍历整棵树，将全部有效域名导出到结构体数组 `outArr`

### Member 2（邓承毓）`member2_query/` — 删除、修改、树内查找与基础统计
- `findInTree(root, fullDomain, outInfo)`：沿孩子兄弟链表逐层直接查找 → 返回 `Status`
- `updateDomain(root, fullDomain, newInfo)`：查找并修改已有域名的分类、IP 等属性 → 返回 `Status`
- `removeDomain(root, fullDomain)`：查找目标节点，先摘链重接，再仅递归释放其 `firstChild` 子树 → 返回 `Status`
- `getStats(root, outTotal, outHeight, outTldCounts)`：统计有效域名总数、树高以及各顶层域数量

### Member 3（邹国鹏）`member3_io_valid/` — 排序、折半查找（优化查询）与输入校验
- `checkDomain(domain)` / `checkIP(ip)`：校验域名与 IPv4 格式是否合法 → 返回 `bool`
- `loadFile(path, root)` / `saveFile(path, root)`：文件读写（读入时自动跳过非法行并调用 `insertDomain`；保存时调 `getAll` 写盘）→ 返回 `Status`
- `generateRandom(count, root)`：随机生成 `count` 条合法域名并写入树 → 返回 `Status`
- `quickSort(arr, count, sortBy)`：手写**快速排序**（按域名字典序或查询次数排序）
- `binarySearch(sortedArr, count, fullDomain, outInfo)`：在排好序的数组上做**折半查找（优化查询）** → 返回 `Status`
- `compareSpeed(root, sortedArr, count, queries, qCount)`：用简单计时对比“树内直接查找”与“排序+折半查找”的耗时

### Member 4（何丞锐）`member4_ui_app/` — EasyX 界面与整组组装
- 提供 EasyX 交互界面（菜单按钮、`InputBox` 弹窗输入、树形层级绘图、顶层域统计柱状图），并串联前 3 人的接口组装为完整程序。

---

## 三、整组标准使用方法（调用顺序）

1. **初始化**：程序启动时调用 Member 1 的 `initTree()` 创建根结点。
2. **三种输入**：
   - 人工输入：先过 Member 3 的 `checkDomain` / `checkIP`，再调 Member 1 的 `insertDomain`；
   - 文件/随机输入：直接调 Member 3 的 `loadFile` 或 `generateRandom`。
3. **管理与基础查统**：删除、修改、树内查找、统计直接调 Member 2 接口；按顶层域分类调 Member 1 的 `listByTLD`。
4. **排序与优化查询**：调 Member 1 的 `getAll` 导出数组 → 调 Member 3 的 `quickSort` 排序 → 调 `binarySearch` 做快速查询，或调 `compareSpeed` 输出性能对比。
5. **退出释放**：程序退出前调 Member 1 的 `destroyTree(root)` 释放内存。
6. **个人独立验收**：每人直接在自己目录下写一个独立的控制台 `main` 测试入口，调用自己负责的接口跑通演示即可。
