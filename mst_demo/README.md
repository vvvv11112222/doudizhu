# Prim 最小生成树动态图演示（Qt）

## 功能
- 随机生成**连通无向网**（随机权值）。
- 随机选择起点并按 Prim 基本思想逐步求解，支持播放/暂停、前进/后退。
- 基于 Prim“割边最小”思想做分支回溯，枚举所有最小生成树（去重后）。
- 图结构同时支持：
  - 边集存储（`QVector<Edge>`）
  - 邻接表（`QVector<QVector<int>>`，存储 incident edge id）

## 构建
```bash
cd mst_demo
cmake -S . -B build
cmake --build build
./build/mst_prim_demo
```

## 说明
- 随机图生成策略：先随机生成一棵树保证连通，再按概率补充额外边。
- “所有最小生成树”通过多起点 + Prim 切分回溯得到，并用边 ID 集合去重。
