# Mission 单独重启与核对准入

## 核心概念

单独重启会创建新 run，会话内任务历史与业务现场状态需要分别核对。

## 底层原理

新 Mission 默认载货 UNKNOWN 并进入 HOLD。既有日志用于诊断，不能自动恢复在内存中执行的任务。检查导航清理、停车、门控和系统就绪，再按支持的条件核对载货。

## 使用场景

处理 Mission 进程重启、旧任务查不到、可能残留导航的现场。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic echo /mission/state --once
ros2 topic echo /motion_guard/enabled --once
ros2 service type /mission/reconcile_load
```

## 当前项目中的实际应用

`reset_world_empty` 默认 false。`MissionCore::reconcile()` 只在多项条件满足时更新货物，部分故障需按项目逻辑全栈重启。 [默认重启参数](../../../src/amr_mission/src/mission_node.cpp#L101) · [对账准入](../../../src/amr_mission/src/mission_core.cpp#L301) · [会话和日志边界](../../../docs/architecture.md#L35)

## 常见问题与误区

将进程存活或新 run 视为安全可发单，或者把旧 ID 立刻重发。

## 关联知识点

[会话内任务去重与快照查询](session-dedup.md) · [取消受理、Nav2 晚响应与 STOPPING 终态](cancel-cleanup.md) · [AMCL 生命周期与三层就绪](../navigation/readiness.md)

## 来源与验证状态

- 原始问答：[Q021](../../../interview/sessions/2026-12-04.md#q021)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
