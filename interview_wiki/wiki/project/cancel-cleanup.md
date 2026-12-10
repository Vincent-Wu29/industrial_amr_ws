# 取消受理、Nav2 晚响应与 STOPPING 终态

## 核心概念

取消请求受理启动清理，清理结果决定最终 CANCELED 或 FAILED。

## 底层原理

若下游接受尚未返回，保留导航 pending。晚拒绝可解除未决，晚接受保存 handle 并定向取消，等待实际终态。未决清空、guard 关闭且持续停稳才允许结束。清理墙钟超时按未决导航或停车证据分别记录错误并锁定故障。

## 使用场景

诊断取消请求已被受理但任务仍 STOPPING，或出现 CANCEL_NOT_CONFIRMED。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 service call /mission/get_transport amr_interfaces/srv/GetTransport "{task_id: TASK-001}"
ros2 topic echo /mission/events
```

## 当前项目中的实际应用

`nav_response()` 处理对应导航代次，`tick()` 的 Stopping 分支判终态。既有 ROS 集成测试覆盖晚接受与取消未确认。 [晚响应](../../../src/amr_mission/src/mission_core.cpp#L159) · [清理终态](../../../src/amr_mission/src/mission_core.cpp#L401) · [迟到目标测试](../../../src/amr_mission/test/test_ros_integration.py#L150)

## 常见问题与误区

把取消受理、下游取消响应或任意 goal 响应直接当成清理完成。

## 关联知识点

[Action goal 响应与回调内等待](../ros2/action-response.md) · [到站停车证据与装卸窗口](docking.md) · [Mission 单独重启与核对准入](restart-reconciliation.md)

## 来源与验证状态

- 原始问答：[Q018](../../../interview/sessions/2026-12-03.md#q018) · [Q019](../../../interview/sessions/2026-12-03.md#q019) · [Q038](../../../interview/sessions/2026-12-08.md#q038)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Action 设计](https://design.ros2.org/articles/actions.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
