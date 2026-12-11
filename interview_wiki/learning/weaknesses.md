# 薄弱知识与错误原因

P0 为当前岗位核心，P1 为常见。条目根据原答缺失和复测表现确定，已通过的口述项目见 [mastery](mastery.md)。

| 优先级 | 技能 | 原答证据 | 缺口 | 下次怎么测 |
|---|---|---|---|---|
| P0 | [DDS 域和 ROS 2 CLI daemon](../wiki/ros2/dds-discovery.md) | [Q052](../raw/interviews/2026-12-11.md#q052) · [Q046](../../interview/sessions/2026-12-10.md#q046) | 能用直接查询定位 daemon 分支，未核对实际仿真进程环境及两种查询均失败的情形。 | 用 `manifest.yaml` 或进程环境解释终端与仿真实际域的差异，给出直接查询仍失败时的排查顺序。 |
| P0 | [Executor 与 Callback Group](../wiki/ros2/executor-callback-groups.md) | [Q054](../raw/interviews/2026-12-11.md#q054) · [Q045](../../interview/sessions/2026-12-09.md#q045) · [Q034](../../interview/sessions/2026-12-08.md#q034) | 能判断默认组等待，并提出独立组与加锁。待明确互斥组的适用范围、线程选择和执行区间判据。 | 对照互斥与可重入组，比较回调时间区间，并说明查询复制快照时的临界区。 |
| P0 | [AMCL 生命周期与三层就绪](../wiki/navigation/readiness.md) | [Q051](../raw/interviews/2026-12-11.md#q051) · [Q044](../../interview/sessions/2026-12-09.md#q044) · [Q039](../../interview/sessions/2026-12-08.md#q039) | 能分物理和总就绪排障，第二段只提控制器，未覆盖其他所需节点和查询新鲜度。 | 给定前两层为 true，结合节点状态、查询时效和诊断区分 inactive 与 stale。 |
| P0 | [取消受理、Nav2 晚响应与 STOPPING 终态](../wiki/project/cancel-cleanup.md) | [Q053](../raw/interviews/2026-12-11.md#q053) · [Q050](../raw/interviews/2026-12-10.md#q050) · [Q038](../../interview/sessions/2026-12-08.md#q038) · [Q019](../../interview/sessions/2026-12-03.md#q019) · [Q018](../../interview/sessions/2026-12-03.md#q018) | 已答出 STOPPING、400 与 401、超时后拒绝新任务，仍缺故障锁的因果、日志关联和晚接受的定向取消依据。 | 用同一导航代次的事件、里程计新鲜度与准入拒绝事件解释两个终态。 |
| P0 | [Nav2 速度链路和运动门控](../wiki/navigation/motion-guard.md) | [Q023](../../interview/sessions/2026-12-04.md#q023) · [Q030](../../interview/sessions/2026-12-07.md#q030) | 能定位 Guard，仍需用许可状态、撤权日志和时间戳细分原因。 | 对一条零速度链路标出上游与异常证据。 |
| P0 | [Mission 单独重启与核对准入](../wiki/project/restart-reconciliation.md) | [Q021](../../interview/sessions/2026-12-04.md#q021) | 知道旧目标可能残留，欠缺 run、载货 UNKNOWN 和重新准入判据。 | 串起旧任务核对、停车、许可、HOLD 与载货处理。 |
| P0 | [到站停车证据与装卸窗口](../wiki/project/docking.md) | [Q005](../../interview/sessions/2026-12-01.md#q005) | 答到 odom 新鲜度，遗漏工位 TF、持续停车、许可关闭与清理终态。 | 列出可开放装卸窗口的全部证据。 |
| P0 | [Action goal 响应与回调内等待](../wiki/ros2/action-response.md) | [Q003](../../interview/sessions/2026-12-01.md#q003) | 拆分 goal 响应、终态与同执行上下文的等待依赖仍不完整。 | 画出导致 future 无法推进的回调时序。 |
| P0 | [业务准入与单执行槽](../wiki/project/admission-slot.md) | [Q055](../raw/interviews/2026-12-11.md#q055) · [Q002](../../interview/sessions/2026-12-01.md#q002) | 已答出占槽与拒绝原因，未解释单线程执行器和去重检查顺序，尚缺可对照的拒绝日志字段。 | 从双 goal 调用时序说明检查、写入历史、返回接受，并按 UUID 核对拒绝原因。 |
| P1 | [第二单被拒的集成验证](../wiki/engineering/integration-admission-test.md) | [Q043](../../interview/sessions/2026-12-09.md#q043) | 能做阶段探测，待补合法输入、BUSY 和第一单完成。 | 为活动期拒绝、原任务不受影响和空槽正向分别写断言。 |
| P1 | [TCP 发送、传输确认与业务接单](../wiki/linux_network/tcp-application-ack.md) | [Q042](../../interview/sessions/2026-12-09.md#q042) | 能判断发送成功不足以证明接单，原因与业务回执语义未答出。 | 比较 send、TCP ACK、任务受理与运输终态。 |
| P1 | [逐行读取 JSONL、筛选与坏行诊断](../wiki/engineering/jsonl-diagnostics.md) | [Q016](../../interview/sessions/2026-12-03.md#q016) · [Q017](../../interview/sessions/2026-12-03.md#q017) · [Q036](../../interview/sessions/2026-12-08.md#q036) · [Q037](../../interview/sessions/2026-12-08.md#q037) | 有逐行处理思路，字段输出、enumerate 解包、stderr 需要运行证据。 | 一份混合样本分开比对结果与坏行报告。 |
| P1 | [Nav2 BT 子动作确认超时](../wiki/project/bt-ack-timeout.md) | [Q026](../../interview/sessions/2026-12-07.md#q026) | 能陈述定位和注入，需明确个人注入值、仓库测试值与通过判据。 | 解释两个 ACK 预算与日志观测的关系。 |
| P1 | [个人联调案例与验证证据](../wiki/engineering/case-evidence.md) | [Q049](../raw/interviews/2026-12-10.md#q049) · [Q025](../../interview/sessions/2026-12-04.md#q025) · [Q026](../../interview/sessions/2026-12-07.md#q026) | 已能口述 AGV 回调超时的排查和处理。重复事件如何识别、SQL 性能归因、修复后的观察仍待补证。 | 独立补述实际去重规则，以及一次能核对响应、状态变化次数和设备恢复的复测。 |
| P1 | [差速底盘轮速与原地转向](../wiki/navigation/differential-drive.md) | [Q022](../../interview/sessions/2026-12-04.md#q022) | 轮向正确，等速条件和速度换算尚需独立给出。 | 用轮距和轮速算一次 v、ω。 |
| P1 | [会话内任务去重与快照查询](../wiki/project/session-dedup.md) | [Q020](../../interview/sessions/2026-12-03.md#q020) | 能按 ID 查重，将会话历史误说成队列。 | 区分相同请求、冲突请求与新 run。 |
| P1 | [TF2 坐标统一与时间可用性](../wiki/navigation/tf-frames-time.md) | [Q011](../../interview/sessions/2026-12-02.md#q011) · [Q013](../../interview/sessions/2026-12-03.md#q013) | 会查链路，需把变换时间与传感器时间对应。 | 区分 TF 缺失、过期和跨时钟三种故障。 |
| P1 | [状态订阅、定向查询与装卸确认接口](../wiki/ros2/mission-interfaces.md) | [Q004](../../interview/sessions/2026-12-01.md#q004) · [Q008](../../interview/sessions/2026-12-02.md#q008) | 会选择 Action 与 Service，需区分操作上报与受理回执；话题和查询对调度的影响需量化。 | 按业务语义区分确认请求、回执和状态更新。 |
| P1 | [const 引用与独立快照](../wiki/cpp/const-reference-snapshot.md) | [Q006](../../interview/sessions/2026-12-02.md#q006) | 能识别引用共享原对象，待补 const 约束和借用寿命。 | 解释删除所有者后仍持有引用的后果。 |
| P1 | [AMR 单笔运输的业务闭环](../wiki/project/transport-lifecycle.md) | [Q001](../../interview/sessions/2026-12-01.md#q001) | 能讲闭环和模块集成，需补各阶段通过条件及个人证据。 | 用一笔 A01→B01 任务串联准入、到站、装卸和终态。 |
