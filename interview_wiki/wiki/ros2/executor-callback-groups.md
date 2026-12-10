# Executor 与 Callback Group

## 核心概念

Executor 调度工作线程。Callback Group 约束回调能否重叠。

## 底层原理

节点默认组是 `MutuallyExclusive`。同一个组的回调可以先后落到不同线程，运行时间不能重叠。不同组允许并行，实际需同时就绪且有空闲线程。

## 使用场景

判断定时器、查询服务和 Action 回调的调度关系。

## 最小代码示例

局部片段，按注释补齐上下文。本轮未独立运行。

```cpp
// 假设测试节点已构造，演示为两个回调分别选组。
auto timers = node->create_callback_group(rclcpp::CallbackGroupType::MutuallyExclusive);
auto queries = node->create_callback_group(rclcpp::CallbackGroupType::MutuallyExclusive);
```

## 当前项目中的实际应用

服务和定时器创建时均沿用默认组，入口为 `rclcpp::spin()`。示例仅是实验配置。 [查询](../../../src/amr_mission/src/mission_node.cpp#L163) · [定时器](../../../src/amr_mission/src/mission_node.cpp#L243) · [执行入口](../../../src/amr_mission/src/mission_node.cpp#L662)

## 常见问题与误区

把默认组解释为固定线程绑定，或把允许并行解释为必然并行。

## 关联知识点

[共享快照复制与 C++ 数据竞争](../cpp/snapshot-data-race.md) · [Action goal 响应与回调内等待](action-response.md)

## 来源与验证状态

- 原始问答：[Q034](../../../interview/sessions/2026-12-08.md#q034) · [Q045](../../../interview/sessions/2026-12-09.md#q045)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Jazzy Callback Group 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Using-callback-groups.rst)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
