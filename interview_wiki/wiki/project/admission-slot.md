# 业务准入与单执行槽

## 核心概念

任务被接受前完成准入并占用执行槽。活动任务存在时，合法且新 ID 的请求返回 BUSY。

## 底层原理

`admit()` 串行检查并写入 `Pending`，随后 goal 回调返回接受。默认单线程执行器防止两个入口同时看到空槽。

## 使用场景

分析两个目标几乎同时到达时如何保持单任务执行。

## 最小代码示例

局部片段，按注释补齐上下文。本轮未独立运行。

```cpp
// 准入成功时更新任务状态并登记会话历史。
const auto reply = core.admit(request, observation);
```

## 当前项目中的实际应用

`MissionCore::admit()` 先检查会话历史和站点，再查占槽、停稳、许可、系统就绪等条件。 [准入和占槽](../../../src/amr_mission/src/mission_core.cpp#L76) · [goal 回调和拒绝记录](../../../src/amr_mission/src/mission_node.cpp#L215)

当前 `rclcpp::spin()` 串行处理回调，检查空槽、写 `PENDING` 和保存会话历史在同一次 goal 回调内完成。需要区分拒绝原因时，按 `task_id` 和 `goal_uuid` 查 `admission_rejected` 的 `error_code`。槽已占用时，合法新 ID 返回 104 `Busy`，同 ID 同站点重发先命中历史检查，返回 102 `Duplicate`。 [执行入口](../../../src/amr_mission/src/mission_node.cpp#L663) · [拒绝记录](../../../src/amr_mission/src/mission_node.cpp#L411) · [原因码定义](../../../src/amr_mission/include/amr_mission/mission_core.hpp#L39)

## 常见问题与误区

等待 accepted 回调才占槽，或看到第二单拒绝就断言一定是 BUSY。

## 关联知识点

[会话内任务去重与快照查询](session-dedup.md) · [第二单被拒的集成验证](../engineering/integration-admission-test.md) · [Executor 与 Callback Group](../ros2/executor-callback-groups.md)

## 来源与验证状态

- 原始问答见 [Q002](../../../interview/sessions/2026-12-01.md#q002) · [Q055](../../raw/interviews/2026-12-11.md#q055)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- Q055 的回调时序与拒绝原因已核对 4ef45ef 源码。本题为口述，未执行 ROS 集成测试。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-11
