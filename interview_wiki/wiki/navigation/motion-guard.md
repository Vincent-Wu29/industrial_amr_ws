# Nav2 速度链路和运动门控

## 核心概念

从上游速度输出到实际底盘指令逐段定位丢失或变零的位置。

## 底层原理

经过 collision_monitor 后，Guard 还依赖显式运动许可、时钟、心跳、传感器、指令新鲜度及速度限制。等待装卸等业务阶段可主动关闭许可。

## 使用场景

已发导航目标但底盘不动，或 `/cmd_vel_nav` 非零而底盘命令为零。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic echo /motion_guard/enabled --once
ros2 topic echo /cmd_vel_nav --once
ros2 topic echo /diff_drive_controller/cmd_vel --once
```

## 当前项目中的实际应用

Nav2 的 `/cmd_vel_plan` 经 collision_monitor 成为 `/cmd_vel_nav`，再经过 `MotionGuard`。日志里的 `COMMAND_STAMP` 和 `HEARTBEAT_SENSOR_OR_CLOCK` 帮助定位。 [碰撞监视输入输出](../../../src/amr_navigation/config/nav2.yaml#L35) · [Guard 入速校验](../../../src/amr_mission/src/motion_guard.cpp#L42) · [撤权分支](../../../src/amr_mission/src/motion_guard.cpp#L117)

## 常见问题与误区

把零速度直接归因于规划失败，或用消息频率代替时间戳新鲜度。

## 关联知识点

[AMCL 生命周期与三层就绪](readiness.md) · [取消受理、Nav2 晚响应与 STOPPING 终态](../project/cancel-cleanup.md) · [到站停车证据与装卸窗口](../project/docking.md)

## 来源与验证状态

- 原始问答：[Q023](../../../interview/sessions/2026-12-04.md#q023) · [Q030](../../../interview/sessions/2026-12-07.md#q030)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ros2_control Jazzy 差速控制器](https://control.ros.org/jazzy/doc/ros2_controllers/diff_drive_controller/doc/userdoc.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
