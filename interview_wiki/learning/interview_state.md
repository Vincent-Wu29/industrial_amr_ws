# 面试会话状态

- 最近完成 [Q055](../raw/interviews/2026-12-11.md#q055)，v2 评分 7.5/10。当前待答 Q056。
- 选题类别为到期复习。复测已逾期的 [Q021](../../interview/sessions/2026-12-04.md#q021)，聚焦新会话的查询边界、载货核对和重新准入。Q056 完成后只计入到期复习。
- 配比窗口从 Q049 统计。项目核心 3、历史薄弱 3、岗位新增 0、到期复习 1。待答题在完成后才计数。
- [第 50 题阶段评估](stage_assessments.md#第五阶段-q041q050) 已完成。下次评估在 Q060 完成后。

## Q056

- 领域为项目技术深挖（Mission 单独重启与核对准入），难度为进阶。
- 主考 [Mission 单独重启与核对准入](../wiki/project/restart-reconciliation.md)，关联 [会话内任务去重与快照查询](../wiki/project/session-dedup.md)。
- 项目依据为 [默认参数与新会话](../../src/amr_mission/src/mission_node.cpp#L101)、[空闲状态发布](../../src/amr_mission/src/mission_node.cpp#L574)、[人工载货核对接口](../../src/amr_mission/src/mission_node.cpp#L199)、[核对条件](../../src/amr_mission/src/mission_core.cpp#L301) 和 [会话历史边界](../../docs/architecture.md#L35)。

在一次隔离调试中，你只重启了 `mission_manager`，Gazebo 世界和 Nav2 进程都保留。调度端还没收到上一单 A 的终态。重启后 `/system/ready` 已经是 `true`，但通过 `/mission/get_transport` 查旧 `task_id` 得到 `found=false`。调度端准备原样重发 A。

你会怎样解释 `found=false`，这次重发会得到什么结果？结合项目说明你会核对哪些现场与会话证据，以及满足什么条件后才会恢复发单。

### 预定评分（v2）

| 维度 | 分值 | 本题依据 |
|---|---:|---|
| 技术正确性 | 4 | 新 run 无旧历史、默认货物 UNKNOWN 和 HOLD、合法重发被 NOT_READY 拒绝，人工核对要满足清理、停车、门控、就绪及载货条件 |
| 原理理解 | 2 | 区分上游旧任务终态、新会话的查询范围和物理/业务准入，说明旧 Nav2 目标或装卸状态需独立确认 |
| 回答完整性 | 1 | 覆盖旧任务查询、重发结果与恢复准入条件 |
| 项目或工程应用 | 2 | 运用旧 run 日志、新 run 状态、导航/停车/门控证据及 `/mission/reconcile_load` 当前 run 和说明取证，核对 EMPTY 后再恢复正常发单 |
| 表达清晰度 | 1 | 按重启后的发现、拒绝和恢复检查解释 |

## 岗位增量候选

以 [历史岗位样本](../raw/job_descriptions/index.md) 选题，未作答前只登记候选方向。近似岗位优先考虑 Linux GDB/core 基础、端侧日志与 IPC、传感器时间对齐、ROS 2 部署与回滚。拿到具体目标 JD 后再核对岗位原文并重排。
