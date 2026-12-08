# B02《线段树及其应用》基础接口规范

> **协作原则**：基于 C++17 STL 模板类实现；`member1/2/3` 用纯标准 C++（不引 EasyX），`member4` 负责 EasyX 界面与动画。

---

## 一、公共约定（`common/`）

### 1. 基础数据结构：`Rect`
- `id`（整数）：矩形编号
- `x1, y1, x2, y2`（`double`）：左下角与右上角坐标（必须满足 `x1 < x2` 且 `y1 < y2`）

### 2. 统一返回码：`Status`
- `OK`：成功
- `ERR_RANGE`：区间或下标越界
- `ERR_INVALID`：矩形坐标非法或参数非法
- `ERR_NOT_FOUND`：未找到指定矩形
- `ERR_IO`：文件读写失败

### 3. 测试文件格式（UTF-8 纯文本）
- **矩形文件**：每行一个矩形 `x1 y1 x2 y2`
- **区间序列文件**：第 1 行个数 $N$，第 2 行 $N$ 个初始值，后续每行 `ADD l r val` / `SET idx val` / `QUERY l r`

---

## 二、各成员最基础接口

### Member 1 `member1_segtree_adt/` — STL 风格线段树模板类
- `build(vec)`：用 `std::vector<T>` 建树
- `pointUpdate(idx, val)`：单点修改（$O(\log n)$）
- `rangeUpdate(l, r, delta)`：区间修改，带懒标记（$O(\log n)$）
- `rangeQuery(l, r)`：区间查询（支持求和 / 最大值 / 最小值，$O(\log n)$）

### Member 2 `member2_rect_union/` — 应用一：矩形并集面积（扫描线）
- `addRect(x1, y1, x2, y2)`：校验并添加矩形 → 返回 `Status`
- `removeRect(id)` / `clear()`：删除指定矩形或清空
- `loadRects(path)` / `generateRandomRects(count)`：文件导入或随机生成矩形
- `calcUnionArea(outArea)`：坐标离散化 + 线段树扫描线求并集总面积 → 返回 `Status`
- `getRects()`：返回当前全部矩形列表（供 EasyX 绘制）

### Member 3 `member3_stats_bench/` — 应用二：动态区间统计与性能对比
- `init(vec)`：初始化区间序列（基于 Member 1 的线段树）
- `addRange(l, r, delta)` / `setPoint(idx, val)`：区间加值与单点修改
- `queryStats(l, r, outSum, outMin, outMax)`：一次查询返回区间总量、最小值、最大值
- `benchmark(n, opCount)`：在规模 $N$ 下对比**线段树 vs 暴力数组**的耗时并返回结果

### Member 4 `member4_ui_app/` — EasyX 界面与集成
- 提供界面入口，调用上面模块展示矩形并集图形、区间动态改查结果与性能对比图。

---

## 三、整组标准使用方法（调用顺序）

1. **矩形并集流程**：调 `addRect` / `loadRects` / `generateRandomRects` 添加矩形 → 调 `calcUnionArea` 算总面积 → `member4` 调 `getRects` 画出矩形与面积结果。
2. **区间统计流程**：调 `init` 建树 → 调 `addRange` / `setPoint` 修改 → 调 `queryStats` 查总量与最值。
3. **性能对比流程**：直接调用 `benchmark(n, opCount)` 获取线段树与暴力法的耗时数据，用于界面展示和实验报告。
4. **个人验收**：每人直接在自己目录下写一个 `main` 测试入口，调用自己模块的这几个接口跑通演示即可。
