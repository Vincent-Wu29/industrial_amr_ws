# const 引用与独立快照

## 核心概念

引用让调用方访问已有对象。`const` 限制经由该引用写入。按值复制可以保存当时的字段值。

## 底层原理

引用与源对象共享地址和寿命，源对象被更新时读到的内容也随之变化。复制前需要满足源对象的存活及同步前提。

## 使用场景

查询任务状态、构造返回消息、保存对比值。

## 最小代码示例

局部片段，按注释补齐上下文。本轮未独立运行。

```cpp
const auto &view = core.current();
auto snapshot = core.current();
```

## 当前项目中的实际应用

`MissionCore::current()` 返回 `const Snapshot &`，`MissionNode` 调用 `find()` 返回活动或历史快照。 [current()](../../../src/amr_mission/include/amr_mission/mission_core.hpp#L158) · [查询服务](../../../src/amr_mission/src/mission_node.cpp#L163)

## 常见问题与误区

长期保存引用期待读取历史状态，或将 const 当成跨线程同步。

## 关联知识点

[共享快照复制与 C++ 数据竞争](snapshot-data-race.md) · [Executor 与 Callback Group](../ros2/executor-callback-groups.md)

## 来源与验证状态

- 原始问答：[Q006](../../../interview/sessions/2026-12-02.md#q006)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[WG21 N4659 · C++17 工作草案](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
