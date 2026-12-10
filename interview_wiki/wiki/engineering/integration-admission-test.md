# 第二单被拒的集成验证

## 核心概念

通过条件同时覆盖拒绝响应、拒绝原因和原任务行为。

## 底层原理

在第一单的不同可观测阶段提交不同的新任务 ID。用合法工位排除参数与去重分支，按任务 ID 将第二单的拒绝与 BUSY 事件对应。第一单的完成结果验证没有被打断。

## 使用场景

验证活动任务占槽，并在控制条件满足后做可接单正向对照。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic echo /mission/state
# 发送合法新 ID 后，检查该 ID 对应的 admission_rejected 事件。
ros2 topic echo /mission/events
```

## 当前项目中的实际应用

既有 T06 是 C++ 核心测试，覆盖 Conflict 和 Busy。Q043 中按多个阶段的 ROS 端到端方案是拟议验证。 [T06](../../../src/amr_mission/test/core_tests.cpp#L33) · [受理事件](../../../src/amr_mission/src/mission_node.cpp#L411) · [BUSY 码](../../../docs/interfaces.md#L26)

## 常见问题与误区

任意拒绝就判定通过，或没有测原任务是否继续完成。

## 关联知识点

[业务准入与单执行槽](../project/admission-slot.md) · [会话内任务去重与快照查询](../project/session-dedup.md) · [逐行读取 JSONL、筛选与坏行诊断](jsonl-diagnostics.md)

## 来源与验证状态

- 原始问答：[Q043](../../../interview/sessions/2026-12-09.md#q043)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- Q043 拟议的分阶段集成用例待运行。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
