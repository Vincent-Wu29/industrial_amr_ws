# unique_ptr 的拷贝、移动与对象寿命

## 核心概念

`std::unique_ptr` 独占管理对象，用移动构造移交所有权。

## 底层原理

拷贝构造被删除。`std::move` 提供可移动表达式，智能指针的移动构造接管原地址并将源置空。最终持有者析构时调用删除器。

## 使用场景

管理节点成员或转交独占资源，区分借用与拥有。

## 最小代码示例

初始化已运行此最小示例。

```cpp
#include <cassert>
#include <memory>
#include <utility>

int main() {
  auto source = std::make_unique<int>(7);
  auto owner = std::move(source);
  assert(!source && *owner == 7);
}
```

## 当前项目中的实际应用

`MissionNode` 初始化并持有 `core_`。查询依赖该成员仍指向任务核心。历史 Q028 有最小程序验证，Q047 为口述复测。 [创建](../../../src/amr_mission/src/mission_node.cpp#L110) · [所有者成员](../../../src/amr_mission/src/mission_node.cpp#L619)

## 常见问题与误区

把独占所有权说成唯一指针地址，或在移动后解引用源。

## 关联知识点

[const 引用与独立快照](const-reference-snapshot.md)

## 来源与验证状态

- 原始问答：[Q027](../../../interview/sessions/2026-12-07.md#q027) · [Q028](../../../interview/sessions/2026-12-07.md#q028) · [Q047](../../../interview/sessions/2026-12-10.md#q047)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[WG21 N4659 · C++17 工作草案](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
