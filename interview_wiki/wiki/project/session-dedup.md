# 会话内任务去重与快照查询

## 核心概念

任务 ID 在一个 run 内关联历史请求与快照。

## 底层原理

相同 ID、相同起止站点返回 Duplicate，同 ID 但站点不同返回 Conflict。客户端通过 ID 查询已有快照；会话内存随进程重启重建。

## 使用场景

客户端提交受理超时、重试或重复发单时排查。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 service call /mission/get_transport amr_interfaces/srv/GetTransport "{task_id: TASK-001}"
```

## 当前项目中的实际应用

`MissionCore::admit()` 查 `history_`，`find()` 返回当前或历史条目。 [去重](../../../src/amr_mission/src/mission_core.cpp#L76) · [find()](../../../src/amr_mission/src/mission_core.cpp#L419)

## 常见问题与误区

把历史快照表说成待运行队列，或推断任务 ID 可跨重启去重。

## 关联知识点

[业务准入与单执行槽](admission-slot.md) · [Mission 单独重启与核对准入](restart-reconciliation.md) · [TCP 发送、传输确认与业务接单](../linux_network/tcp-application-ack.md)

## 来源与验证状态

- 原始问答：[Q020](../../../interview/sessions/2026-12-03.md#q020)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
