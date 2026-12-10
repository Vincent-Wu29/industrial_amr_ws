# AMR 单笔运输的业务闭环

## 核心概念

一笔运输依次经历业务准入、到取货点、装货、到卸货点、卸货和任务终态。

## 底层原理

`MissionCore` 计算状态迁移并输出 Effect，ROS 适配层执行导航、门控和日志等动作。每段导航成功后还要验证到站与停止。

## 使用场景

向面试官说明模块分工、接口和个人贡献，围绕一笔任务展开。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 action info /mission/execute_transport
ros2 service type /mission/confirm_operation
```

## 当前项目中的实际应用

任务节点使用 ROS 2 Action 受理双段运输，`MissionCore::tick()` 驱动阶段迁移。 [系统架构](../../../docs/architecture.md#L1) · [业务 Action](../../../src/amr_mission/src/mission_node.cpp#L215) · [阶段迁移](../../../src/amr_mission/src/mission_core.cpp#L345)

## 常见问题与误区

把 Nav2 导航成功等同于业务已经装卸完成，或将整个项目能力都表述为个人实测成果。

## 关联知识点

[业务准入与单执行槽](admission-slot.md) · [到站停车证据与装卸窗口](docking.md) · [个人联调案例与验证证据](../engineering/case-evidence.md)

## 来源与验证状态

- 原始问答：[Q001](../../../interview/sessions/2026-12-01.md#q001)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
