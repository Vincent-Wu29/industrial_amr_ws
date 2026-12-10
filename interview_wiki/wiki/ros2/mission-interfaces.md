# 状态订阅、定向查询与装卸确认接口

## 核心概念

Topic 提供连续状态，Service 提供短请求与响应，Action 管理可反馈、可取消的长任务。

## 底层原理

状态流适合面板监控，`task_id` 查询按需取指定快照。工位上报装卸结果，Mission 返回确认受理的回执，两者语义各自独立。频繁查询会增加执行器调度工作。

## 使用场景

选择监控、派单、查历史和工位上报接口。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic info /mission/state -v
ros2 service type /mission/get_transport
ros2 service type /mission/confirm_operation
```

## 当前项目中的实际应用

`ExecuteTransport` 负责业务目标。`GetTransport` 查询当前会话，`ConfirmOperation` 校验交互上下文。 [接口表](../../../docs/interfaces.md#L7) · [确认服务](../../../src/amr_mission/src/mission_node.cpp#L187)

## 常见问题与误区

把服务回执视为物理装卸成功，或用高频轮询替代日常状态订阅。

## 关联知识点

[Action goal 响应与回调内等待](action-response.md) · [QoS 持久性与晚加入读者](qos-durability.md) · [到站停车证据与装卸窗口](../project/docking.md)

## 来源与验证状态

- 原始问答：[Q004](../../../interview/sessions/2026-12-01.md#q004) · [Q008](../../../interview/sessions/2026-12-02.md#q008)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Action 设计](https://design.ros2.org/articles/actions.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
