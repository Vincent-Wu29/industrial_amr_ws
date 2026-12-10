# 到站停车证据与装卸窗口

## 核心概念

Nav2 成功后进入到站检查，工位确认窗口需要独立的停车、位姿和门控证据。

## 底层原理

`MissionNode::observation()` 汇总新鲜 odom、持续低速及地图位姿。`MissionCore::tick()` 用停稳、工位附近和许可关闭开放装卸窗口。就绪丢失、阶段超时或后续停车清理异常可改变终态。

## 使用场景

到站后里程计停发、TF 不新鲜或机器人越界时定位。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic echo /mission/state --once
ros2 topic echo /odom --once
ros2 run tf2_ros tf2_echo map base_footprint
```

## 当前项目中的实际应用

`observation()` 检查收到的时间、源时间戳和停稳持续时间，`DockPickup/DockDropoff` 分支决定进入等待装卸或清理。 [停车观测](../../../src/amr_mission/src/mission_node.cpp#L310) · [到站分支](../../../src/amr_mission/src/mission_core.cpp#L378)

## 常见问题与误区

用最后一帧零速证明当前已停车，或把 dock 阶段超时等同于业务已经终结。

## 关联知识点

[TF2 坐标统一与时间可用性](../navigation/tf-frames-time.md) · [AMCL 生命周期与三层就绪](../navigation/readiness.md) · [取消受理、Nav2 晚响应与 STOPPING 终态](cancel-cleanup.md)

## 来源与验证状态

- 原始问答：[Q005](../../../interview/sessions/2026-12-01.md#q005)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
