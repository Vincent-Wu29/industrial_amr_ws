# 复习队列

截至 2026-12-11，共 28 个主题，其中 15 个已到期或逾期。首轮以最近主考答复日为锚点，导入时没有虚构已经完成的复习。超过日期的条目保留原日。以后根据独立复测用 1、3、7、14、30 天推进。

| 下次日期 | 间隔 | 状态 | 优先级 | 知识点 | 最近依据 | 复测目标 |
|---|---:|---|---|---|---|---|
| 2026-12-02 | 1 天 | 逾期 | P0 | [Action goal 响应与回调内等待](../wiki/ros2/action-response.md) | [Q003](../../interview/sessions/2026-12-01.md#q003) | 画出导致 future 无法推进的回调时序。 |
| 2026-12-02 | 1 天 | 逾期 | P0 | [到站停车证据与装卸窗口](../wiki/project/docking.md) | [Q005](../../interview/sessions/2026-12-01.md#q005) | 列出可开放装卸窗口的全部证据。 |
| 2026-12-05 | 1 天 | 逾期 | P0 | [Mission 单独重启与核对准入](../wiki/project/restart-reconciliation.md) | [Q021](../../interview/sessions/2026-12-04.md#q021) | 串起旧任务核对、停车、许可、HOLD 与载货处理。 |
| 2026-12-08 | 1 天 | 逾期 | P0 | [Nav2 速度链路和运动门控](../wiki/navigation/motion-guard.md) | [Q030](../../interview/sessions/2026-12-07.md#q030) | 对一条零速度链路标出上游与异常证据。 |
| 2026-12-02 | 1 天 | 逾期 | P1 | [AMR 单笔运输的业务闭环](../wiki/project/transport-lifecycle.md) | [Q001](../../interview/sessions/2026-12-01.md#q001) | 用一笔 A01→B01 任务串联准入、到站、装卸和终态。 |
| 2026-12-04 | 1 天 | 逾期 | P1 | [TF2 坐标统一与时间可用性](../wiki/navigation/tf-frames-time.md) | [Q013](../../interview/sessions/2026-12-03.md#q013) | 区分 TF 缺失、过期和跨时钟三种故障。 |
| 2026-12-05 | 3 天 | 逾期 | P1 | [状态订阅、定向查询与装卸确认接口](../wiki/ros2/mission-interfaces.md) | [Q008](../../interview/sessions/2026-12-02.md#q008) | 按业务语义区分确认请求、回执和状态更新。 |
| 2026-12-05 | 3 天 | 逾期 | P1 | [const 引用与独立快照](../wiki/cpp/const-reference-snapshot.md) | [Q006](../../interview/sessions/2026-12-02.md#q006) | 解释删除所有者后仍持有引用的后果。 |
| 2026-12-06 | 3 天 | 逾期 | P1 | [会话内任务去重与快照查询](../wiki/project/session-dedup.md) | [Q020](../../interview/sessions/2026-12-03.md#q020) | 区分相同请求、冲突请求与新 run。 |
| 2026-12-07 | 3 天 | 逾期 | P1 | [差速底盘轮速与原地转向](../wiki/navigation/differential-drive.md) | [Q022](../../interview/sessions/2026-12-04.md#q022) | 用轮距和轮速算一次 v、ω。 |
| 2026-12-09 | 1 天 | 逾期 | P1 | [逐行读取 JSONL、筛选与坏行诊断](../wiki/engineering/jsonl-diagnostics.md) | [Q037](../../interview/sessions/2026-12-08.md#q037) | 一份混合样本分开比对结果与坏行报告。 |
| 2026-12-10 | 1 天 | 逾期 | P1 | [TCP 发送、传输确认与业务接单](../wiki/linux_network/tcp-application-ack.md) | [Q042](../../interview/sessions/2026-12-09.md#q042) | 比较 send、TCP ACK、任务受理与运输终态。 |
| 2026-12-10 | 1 天 | 逾期 | P1 | [第二单被拒的集成验证](../wiki/engineering/integration-admission-test.md) | [Q043](../../interview/sessions/2026-12-09.md#q043) | 为活动期拒绝、原任务不受影响和空槽正向分别写断言。 |
| 2026-12-10 | 3 天 | 逾期 | P1 | [Nav2 BT 子动作确认超时](../wiki/project/bt-ack-timeout.md) | [Q026](../../interview/sessions/2026-12-07.md#q026) | 解释两个 ACK 预算与日志观测的关系。 |
| 2026-12-11 | 1 天 | 到期 | P1 | [个人联调案例与验证证据](../wiki/engineering/case-evidence.md) | [Q049](../raw/interviews/2026-12-10.md#q049) | 补述实际的重复回调识别规则，以及状态只变更一次、重试获成功回执和设备继续执行的复测证据。 |
| 2026-12-12 | 1 天 | 待到期 | P0 | [DDS 域和 ROS 2 CLI daemon](../wiki/ros2/dds-discovery.md) | [Q052](../raw/interviews/2026-12-11.md#q052) | 用同一轮仿真产物或进程环境核对实际域和 RMW，解释直接查询仍失败时怎样取证。 |
| 2026-12-12 | 1 天 | 待到期 | P0 | [AMCL 生命周期与三层就绪](../wiki/navigation/readiness.md) | [Q051](../raw/interviews/2026-12-11.md#q051) | 前两层为 true 时，用节点状态、查询时效和诊断区分 inactive 与 stale。 |
| 2026-12-12 | 1 天 | 待到期 | P0 | [取消受理、Nav2 晚响应与 STOPPING 终态](../wiki/project/cancel-cleanup.md) | [Q053](../raw/interviews/2026-12-11.md#q053) | 按任务 ID 和导航代次串起回执、终态及里程计证据，并解释故障锁导致 HOLD。 |
| 2026-12-12 | 1 天 | 待到期 | P0 | [Executor 与 Callback Group](../wiki/ros2/executor-callback-groups.md) | [Q054](../raw/interviews/2026-12-11.md#q054) | 对照两种组类型、用起止时间判定重叠、说明如何同步查询快照。 |
| 2026-12-12 | 1 天 | 待到期 | P0 | [业务准入与单执行槽](../wiki/project/admission-slot.md) | [Q055](../raw/interviews/2026-12-11.md#q055) | 以 goal 回调时序说明单线程准入、去重顺序和日志判据。 |
| 2026-12-14 | 7 天 | 待到期 | P2 | [ROS 2 工作空间加载与安装前缀](../wiki/linux_network/workspace-overlay.md) | [Q029](../../interview/sessions/2026-12-07.md#q029) | 用不同输入独立复述或演示。 |
| 2026-12-15 | 7 天 | 待到期 | P2 | [AMCL、SLAM Toolbox 与 map 到 odom](../wiki/navigation/amcl-localization.md) | [Q031](../../interview/sessions/2026-12-08.md#q031) | 用不同输入独立复述或演示。 |
| 2026-12-15 | 7 天 | 待到期 | P2 | [Linux 持续高 CPU 进程排查](../wiki/linux_network/process-cpu.md) | [Q035](../../interview/sessions/2026-12-08.md#q035) | 用不同输入独立复述或演示。 |
| 2026-12-15 | 7 天 | 待到期 | P2 | [QoS 持久性与晚加入读者](../wiki/ros2/qos-durability.md) | [Q033](../../interview/sessions/2026-12-08.md#q033) | 用不同输入独立复述或演示。 |
| 2026-12-15 | 7 天 | 待到期 | P2 | [共享快照复制与 C++ 数据竞争](../wiki/cpp/snapshot-data-race.md) | [Q040](../../interview/sessions/2026-12-08.md#q040) | 用不同输入独立复述或演示。 |
| 2026-12-15 | 7 天 | 待到期 | P2 | [QoS 可靠性请求与提供](../wiki/ros2/qos-reliability.md) | [Q032](../../interview/sessions/2026-12-08.md#q032) | 用不同输入独立复述或演示。 |
| 2026-12-17 | 7 天 | 待到期 | P2 | [TCP 字节流与 JSON 分帧](../wiki/linux_network/tcp-framing.md) | [Q048](../../interview/sessions/2026-12-10.md#q048) | 用不同输入独立复述或演示。 |
| 2026-12-17 | 7 天 | 待到期 | P2 | [unique_ptr 的拷贝、移动与对象寿命](../wiki/cpp/unique-ptr-ownership.md) | [Q047](../../interview/sessions/2026-12-10.md#q047) | 用不同输入独立复述或演示。 |
