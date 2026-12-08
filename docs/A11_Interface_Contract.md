# A11《互联网域名信息管理系统》基础接口规范

> **协作原则**：每人只在自己目录写代码；`member1/2/3` 用纯标准 C++17（不引 EasyX），`member4` 负责 EasyX 界面组装。

---

## 一、公共约定（`common/`）

### 1. 基础数据结构：`DomainInfo`
- `fullDomain`（字符串）：完整域名，统一小写，如 `www.neu.edu.cn`
- `category`（字符串）：分类，如 `教育` / `商业`
- `ip`（字符串）：IPv4 地址，非叶节点可为空
- `hitCount`（整数）：查询次数（用于统计与排序）

### 2. 统一返回码：`Status`
- `OK`：成功
- `ERR_INVALID`：域名或 IP 格式非法
- `ERR_EXISTS`：域名已存在
- `ERR_NOT_FOUND`：未找到
- `ERR_IO`：文件读写失败

### 3. 数据文件格式（UTF-8 文本/CSV）
每行一条记录：`fullDomain,category,ip,hitCount`

---

## 二、各成员最基础接口

### Member 1（谢哲贤）`member1_tree/` — 孩子兄弟链表域名树
- `insert(info)`：插入一条域名记录 → 返回 `Status`
- `remove(fullDomain)`：删除指定域名及其子域 → 返回 `Status`
- `update(fullDomain, newInfo)`：修改域名信息 → 返回 `Status`
- `findInTree(fullDomain, outInfo)`：在孩子兄弟链表中直接查找 → 返回 `Status`
- `getAll(outList)`：遍历导出全部域名记录（供查询、统计、保存和绘图使用）

### Member 2（邓承毓）`member2_query/` — 优化查询、排序与统计
- `sync(tree)`：同步树中数据，重建优化索引（如哈希表）
- `fastFind(fullDomain, outInfo)`：使用优化方式快速查询 → 返回 `Status`
- `sortList(inOutList, sortBy)`：按域名 / 分类 / 查询次数排序
- `getStats(tree, outStats)`：统计总域名数与各顶层域（`cn`/`com` 等）数量
- `compareSpeed(tree, queries)`：对比“树直接查”与“优化查”的耗时

### Member 3（邹国鹏）`member3_io_valid/` — 校验、文件读写与随机生成
- `checkDomain(domain)` / `checkIP(ip)`：校验域名与 IPv4 是否合法 → 返回 `bool`
- `loadFile(path, tree)`：从文件读取数据，自动跳过非法行并插入树 → 返回 `Status`
- `saveFile(path, tree)`：将树中全部记录保存到文件 → 返回 `Status`
- `generateRandom(count, tree)`：随机生成 `count` 条合法域名并写入树 → 返回 `Status`

### Member 4（何丞锐）`member4_ui_app/` — EasyX 界面与集成
- 提供界面入口，调用上面 3 个模块完成录入、展示、查询、统计和耗时对比。

---

## 三、整组标准使用方法（调用顺序）

1. **输入数据**：人工输入先过 `checkDomain` / `checkIP` 再调 `insert`；文件或随机输入直接调 `loadFile` 或 `generateRandom`。
2. **同步索引**：每次增删改或导入完成后，调用一次 `sync(tree)` 保持查询索引最新。
3. **查询与统计**：日常查询调 `fastFind`，性能对比调 `compareSpeed`，统计调 `getStats`，排序先 `getAll` 再 `sortList`。
4. **界面绘图**：`member4` 通过 `getAll`（或按层级拆分）拿到数据后用 EasyX 绘制树形结构与统计图。
5. **个人验收**：每人直接在自己目录下写一个 `main` 测试入口，调用自己模块的这几个接口跑通演示即可。
