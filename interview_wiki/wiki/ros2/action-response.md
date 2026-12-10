# Action goal 响应与回调内等待

## 核心概念

Action 将 goal 接受、feedback、取消响应和最终 result 分为不同交互。

## 底层原理

客户端的响应处理使 future 就绪。如果阻塞回调占据了响应所需的执行线程或互斥组，响应无法由该执行路径及时处理。

## 使用场景

在任务状态机中异步发送 Nav2 goal，有界等待返回或失败事件。

## 最小代码示例

局部片段，按注释补齐上下文。本轮未独立运行。

```cpp
// goal 已构造，options 注册 goal 响应、反馈和结果回调。
client->async_send_goal(goal, options);
```

## 当前项目中的实际应用

`MissionNode::send_nav()` 注册 `SendGoalOptions` 并发出导航目标。 [send_nav()](../../../src/amr_mission/src/mission_node.cpp#L519) · [单线程执行入口](../../../src/amr_mission/src/mission_node.cpp#L662)

## 常见问题与误区

把 server 可用当成 goal 接受，或同步等待终态而占住响应所需的回调执行资源。

## 关联知识点

[Executor 与 Callback Group](executor-callback-groups.md) · [取消受理、Nav2 晚响应与 STOPPING 终态](../project/cancel-cleanup.md)

## 来源与验证状态

- 原始问答：[Q003](../../../interview/sessions/2026-12-01.md#q003)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Action 设计](https://design.ros2.org/articles/actions.html) · [ROS 2 Jazzy Callback Group 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Using-callback-groups.rst) · [rclcpp_action Jazzy Client 源码](https://raw.githubusercontent.com/ros2/rclcpp/jazzy/rclcpp_action/include/rclcpp_action/client.hpp)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
