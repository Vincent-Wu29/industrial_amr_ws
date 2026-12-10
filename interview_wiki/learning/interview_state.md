# 面试会话状态

- 最近完成 [Q050](../raw/interviews/2026-12-10.md#q050)，v2 评分 6/10。当前待答 Q051。
- 选题目的为项目核心，继续考察启动链路及 [Q044](../../interview/sessions/2026-12-09.md#q044) 遗留的物理就绪缺口，并要求从运行时证据区分物理失败与总就绪失败。
- 配比窗口从 Q049 统计。项目核心 1、历史薄弱 1、岗位新增 0、到期复习 0。待答题在完成后才计数。
- [第 50 题阶段评估](stage_assessments.md#第五阶段-q041q050) 已完成。下次评估在 Q060 完成后。

## Q051

- 领域为项目技术深挖（启动与定位就绪），难度为进阶。
- 主考 [AMCL 生命周期与三层就绪](../wiki/navigation/readiness.md)。
- 项目依据为 [物理条件](../../src/amr_bringup/scripts/readiness_monitor#L134)、[定位与总就绪](../../src/amr_bringup/scripts/readiness_monitor#L150) 和 [分阶段启动条件](../../src/amr_bringup/scripts/lifecycle_coordinator#L117)。

固定地图模式下，`/amcl` 已经是 `active`。你先读到 `/system/physical_ready`、`/system/localization_ready` 和 `/system/ready` 都是 `false`。修复一处问题后，前两个变成了 `true`，但 `/system/ready` 仍为 `false`。请结合当前项目说明，两次观测分别应该优先查哪一层，你会用哪些运行时证据定位问题并确认就绪恢复？

### 预定评分（v2）

| 维度 | 分值 | 本题依据 |
|---|---:|---|
| 技术正确性 | 4 | 第一段从时钟、输入新鲜度、底盘控制器、局部 TF 等物理条件排查，第二段检查项目所需生命周期节点的 ACTIVE 状态和查询新鲜度 |
| 原理理解 | 2 | 解释三层就绪条件逐级累积，说明 AMCL active 对物理、定位与系统总就绪各自能说明的范围 |
| 回答完整性 | 1 | 覆盖两次观测的排查顺序、证据和恢复判据 |
| 项目或工程应用 | 2 | 引用项目诊断项、状态查询或日志，给出可执行检查与清晰的通过信号 |
| 表达清晰度 | 1 | 按两次观测顺序说明判断和观测项 |

## 岗位增量候选

以 [历史岗位样本](../raw/job_descriptions/index.md) 选题，未作答前只登记候选方向。近似岗位优先考虑 Linux GDB/core 基础、端侧日志与 IPC、传感器时间对齐、ROS 2 部署与回滚。拿到具体目标 JD 后再核对岗位原文并重排。
