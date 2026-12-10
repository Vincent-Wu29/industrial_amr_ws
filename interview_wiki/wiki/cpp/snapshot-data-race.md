# 共享快照复制与 C++ 数据竞争

## 核心概念

读取共享对象的普通字段和另一线程写同一字段可能冲突。

## 底层原理

没有适当的 happens-before 时，非原子冲突访问构成数据竞争，行为未定义。需要在复制期间保护源对象，所有相关写入遵守同一同步协议。

## 使用场景

把节点改为允许查询和定时器真正并行时评估共享状态。

## 最小代码示例

局部片段，按注释补齐上下文。本轮未独立运行。

```cpp
// 假设所有写入也使用同一个 mutex
std::lock_guard<std::mutex> lock(mutex);
auto snapshot = core.current();
```

## 当前项目中的实际应用

`MissionCore::update_time()` 会更新耗时，`MissionNode` 由单线程执行器调度。示例是并行改造方案。 [字段写入](../../../src/amr_mission/src/mission_core.cpp#L58) · [执行器入口](../../../src/amr_mission/src/mission_node.cpp#L662)

## 常见问题与误区

只保护读侧，或认为按值复制能自动消除读取源对象时的竞争。

## 关联知识点

[const 引用与独立快照](const-reference-snapshot.md) · [Executor 与 Callback Group](../ros2/executor-callback-groups.md)

## 来源与验证状态

- 原始问答：[Q007](../../../interview/sessions/2026-12-02.md#q007) · [Q040](../../../interview/sessions/2026-12-08.md#q040)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[WG21 N4659 · C++17 工作草案](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
