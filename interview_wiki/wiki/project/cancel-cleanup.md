# 取消受理、Nav2 晚响应与 STOPPING 终态

## 核心概念

取消请求受理启动清理，清理结果决定最终 CANCELED 或 FAILED。

## 底层原理

若下游接受尚未返回，保留导航 pending。晚拒绝可解除未决，晚接受把导航从 pending 转为 active，并用 goal handle 定向取消。取消受理回执仅记录为事件，任务仍可查到 STOPPING。导航最终结果清除未决导航、无待完成的运动使能请求、guard 关闭且持续停稳才允许结束。清理墙钟超时仍有未决导航或使能请求时返回 400 CANCEL_NOT_CONFIRMED。只有停车或门控的证据未满足时返回 401 STOP_NOT_CONFIRMED，两种超时均进入 FAILED 并锁定故障。

## 使用场景

诊断取消请求已被受理但任务仍 STOPPING，或出现 CANCEL_NOT_CONFIRMED。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 service call /mission/get_transport amr_interfaces/srv/GetTransport "{task_id: TASK-001}"
ros2 topic echo /mission/events
```

## 当前项目中的实际应用

`nav_response()` 处理对应导航代次，`tick()` 的 Stopping 分支判终态。可按任务 ID 查询 STOPPING，在事件记录里对照 `nav_cancel_requested`、`nav_cancel_response` 与 `nav_result`。既有 ROS 集成测试覆盖晚接受与取消未确认。 [晚响应](../../../src/amr_mission/src/mission_core.cpp#L159) · [清理终态](../../../src/amr_mission/src/mission_core.cpp#L401) · [取消回执事件](../../../src/amr_mission/src/mission_node.cpp#L442) · [最终结果事件](../../../src/amr_mission/src/mission_node.cpp#L547) · [迟到目标测试](../../../src/amr_mission/test/test_ros_integration.py#L150)

排查超时时，按 `run_id`、`task_id` 和导航代次对齐取消回执、导航结果与 `terminal` 事件，并用 `/odom` 的接收时间和消息时间戳核对 `stopped` 观测。400 和 401 均设置 `fault_latched_`。终态释放活动任务槽后，`hold()` 仍阻止新的合法任务准入，拒绝原因可在 `admission_rejected` 中核对。 [故障锁与 HOLD](../../../src/amr_mission/src/mission_core.cpp#L24) · [准入条件](../../../src/amr_mission/src/mission_core.cpp#L93) · [准入事件](../../../src/amr_mission/src/mission_node.cpp#L222) · [停车观测](../../../src/amr_mission/src/mission_node.cpp#L310)

## 常见问题与误区

把取消受理、下游取消响应或任意 goal 响应直接当成清理完成。

## 关联知识点

[Action goal 响应与回调内等待](../ros2/action-response.md) · [到站停车证据与装卸窗口](docking.md) · [Mission 单独重启与核对准入](restart-reconciliation.md)

## 来源与验证状态

- 原始问答见 [Q018](../../../interview/sessions/2026-12-03.md#q018) · [Q019](../../../interview/sessions/2026-12-03.md#q019) · [Q038](../../../interview/sessions/2026-12-08.md#q038) · [Q050](../../raw/interviews/2026-12-10.md#q050)。Q050 已能区分取消受理与最终结果，当前查询状态、错误码和锁故障待复测。
- 2026-12-10 再核对 Mission 源码和已有夹具，本次面试无运行证据。
- [Q053](../../raw/interviews/2026-12-11.md#q053) 已口述答出查询、错误码和准入结果。4ef45ef 源码复核了停车证据、终态与故障锁，个人日志取证和实践仍待验证。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Action 设计](https://design.ros2.org/articles/actions.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-11
