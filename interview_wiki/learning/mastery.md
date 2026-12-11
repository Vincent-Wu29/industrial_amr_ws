# 个人掌握度

Q001–Q048 保留原题整题评分 v1，Q049 起单独标注 v2。主考成绩与考察深度来自学习者原答。关联题提供上下文，口述复测与个人代码实操分别登记。

| 知识点 | 主考历史分 | 最近分 | 考察深度 | 个人口述证据 | 个人实践 | 下次复习 |
|---|---|---:|---|---|---|---|
| [const 引用与独立快照](../wiki/cpp/const-reference-snapshot.md) | [Q006](../../interview/sessions/2026-12-02.md#q006) 8.5 | 8.5/10 | 基础 | 部分复测或证据待补 | 无运行证据 | 2026-12-05 |
| [共享快照复制与 C++ 数据竞争](../wiki/cpp/snapshot-data-race.md) | [Q007](../../interview/sessions/2026-12-02.md#q007) 0 · [Q040](../../interview/sessions/2026-12-08.md#q040) 10 | 10/10 | 进阶 | 口述复测通过 | 无运行证据 · [P02](practice_tasks.md#p02-回调时间线45-分钟p0) | 2026-12-15 |
| [unique_ptr 的拷贝、移动与对象寿命](../wiki/cpp/unique-ptr-ownership.md) | [Q027](../../interview/sessions/2026-12-07.md#q027) 7.5 · [Q028](../../interview/sessions/2026-12-07.md#q028) 0 · [Q047](../../interview/sessions/2026-12-10.md#q047) 10 | 10/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-17 |
| [Action goal 响应与回调内等待](../wiki/ros2/action-response.md) | [Q003](../../interview/sessions/2026-12-01.md#q003) 4.5 | 4.5/10 | 进阶 | 待补核心条件 | 无运行证据 | 2026-12-02 |
| [状态订阅、定向查询与装卸确认接口](../wiki/ros2/mission-interfaces.md) | [Q004](../../interview/sessions/2026-12-01.md#q004) 8 · [Q008](../../interview/sessions/2026-12-02.md#q008) 8 | 8/10 | 基础 | 部分复测或证据待补 | 无运行证据 | 2026-12-05 |
| [QoS 可靠性请求与提供](../wiki/ros2/qos-reliability.md) | [Q010](../../interview/sessions/2026-12-02.md#q010) 0 · [Q032](../../interview/sessions/2026-12-08.md#q032) 10 | 10/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-15 |
| [QoS 持久性与晚加入读者](../wiki/ros2/qos-durability.md) | [Q009](../../interview/sessions/2026-12-02.md#q009) 0 · [Q033](../../interview/sessions/2026-12-08.md#q033) 9.5 | 9.5/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-15 |
| [Executor 与 Callback Group](../wiki/ros2/executor-callback-groups.md) | [Q034](../../interview/sessions/2026-12-08.md#q034) 2（v1） · [Q045](../../interview/sessions/2026-12-09.md#q045) 7.5（v1） · [Q054](../raw/interviews/2026-12-11.md#q054) 8.5（v2） | 8.5/10（v2） | 进阶 | 能判断同组等待，提出分组与同步锁，待补互斥组的适用范围和重叠判据 | 无运行证据 · [P02](practice_tasks.md#p02-回调时间线45-分钟p0) | 2026-12-12 |
| [DDS 域和 ROS 2 CLI daemon](../wiki/ros2/dds-discovery.md) | [Q046](../../interview/sessions/2026-12-10.md#q046) 0（v1） · [Q052](../raw/interviews/2026-12-11.md#q052) 6（v2） | 6/10（v2） | 进阶 | 能直接查询并判断 daemon 分支，待补实际仿真域取证和直接查询失败分支 | 无运行证据 · [P01](practice_tasks.md#p01-dds-图发现对照25-分钟p0) | 2026-12-12 |
| [TF2 坐标统一与时间可用性](../wiki/navigation/tf-frames-time.md) | [Q011](../../interview/sessions/2026-12-02.md#q011) 8.5 · [Q013](../../interview/sessions/2026-12-03.md#q013) 7 | 7/10 | 基础 | 待补核心条件 | 无运行证据 | 2026-12-04 |
| [AMCL、SLAM Toolbox 与 map 到 odom](../wiki/navigation/amcl-localization.md) | [Q012](../../interview/sessions/2026-12-02.md#q012) 2 · [Q024](../../interview/sessions/2026-12-04.md#q024) 8 · [Q031](../../interview/sessions/2026-12-08.md#q031) 8.5 | 8.5/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-15 |
| [AMCL 生命周期与三层就绪](../wiki/navigation/readiness.md) | [Q039](../../interview/sessions/2026-12-08.md#q039) 0（v1） · [Q044](../../interview/sessions/2026-12-09.md#q044) 9（v1） · [Q051](../raw/interviews/2026-12-11.md#q051) 7.5（v2） | 7.5/10（v2） | 进阶 | 已补物理前置条件及三层恢复判据，待补总就绪所需节点和状态查询新鲜度 | 无运行证据 | 2026-12-12 |
| [差速底盘轮速与原地转向](../wiki/navigation/differential-drive.md) | [Q022](../../interview/sessions/2026-12-04.md#q022) 8 | 8/10 | 基础 | 部分复测或证据待补 | 无运行证据 | 2026-12-07 |
| [Nav2 速度链路和运动门控](../wiki/navigation/motion-guard.md) | [Q023](../../interview/sessions/2026-12-04.md#q023) 0 · [Q030](../../interview/sessions/2026-12-07.md#q030) 8 | 8/10 | 进阶 | 部分复测或证据待补 | 无运行证据 | 2026-12-08 |
| [Linux 持续高 CPU 进程排查](../wiki/linux_network/process-cpu.md) | [Q014](../../interview/sessions/2026-12-03.md#q014) 0 · [Q035](../../interview/sessions/2026-12-08.md#q035) 9.5 | 9.5/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-15 |
| [ROS 2 工作空间加载与安装前缀](../wiki/linux_network/workspace-overlay.md) | [Q015](../../interview/sessions/2026-12-03.md#q015) 6.5 · [Q029](../../interview/sessions/2026-12-07.md#q029) 9.5 | 9.5/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-14 |
| [TCP 字节流与 JSON 分帧](../wiki/linux_network/tcp-framing.md) | [Q041](../../interview/sessions/2026-12-09.md#q041) 0 · [Q048](../../interview/sessions/2026-12-10.md#q048) 9.5 | 9.5/10 | 基础 | 口述复测通过 | 无运行证据 | 2026-12-17 |
| [TCP 发送、传输确认与业务接单](../wiki/linux_network/tcp-application-ack.md) | [Q042](../../interview/sessions/2026-12-09.md#q042) 2 | 2/10 | 基础 | 待补核心条件 | 无运行证据 | 2026-12-10 |
| [AMR 单笔运输的业务闭环](../wiki/project/transport-lifecycle.md) | [Q001](../../interview/sessions/2026-12-01.md#q001) 7 | 7/10 | 基础 | 待补核心条件 | 无运行证据 | 2026-12-02 |
| [业务准入与单执行槽](../wiki/project/admission-slot.md) | [Q002](../../interview/sessions/2026-12-01.md#q002) 6（v1） · [Q055](../raw/interviews/2026-12-11.md#q055) 7.5（v2） | 7.5/10（v2） | 进阶 | 能定位 admit 内占槽并区分两类拒绝，待解释当前执行器为何阻止检查与占槽交错 | 无运行证据 | 2026-12-12 |
| [会话内任务去重与快照查询](../wiki/project/session-dedup.md) | [Q020](../../interview/sessions/2026-12-03.md#q020) 8 | 8/10 | 基础 | 部分复测或证据待补 | 无运行证据 | 2026-12-06 |
| [到站停车证据与装卸窗口](../wiki/project/docking.md) | [Q005](../../interview/sessions/2026-12-01.md#q005) 7.5 | 7.5/10 | 进阶 | 待补核心条件 | 无运行证据 | 2026-12-02 |
| [取消受理、Nav2 晚响应与 STOPPING 终态](../wiki/project/cancel-cleanup.md) | [Q018](../../interview/sessions/2026-12-03.md#q018) 7.5（v1） · [Q019](../../interview/sessions/2026-12-03.md#q019) 0（v1） · [Q038](../../interview/sessions/2026-12-08.md#q038) 6.5（v1） · [Q050](../raw/interviews/2026-12-10.md#q050) 6（v2） · [Q053](../raw/interviews/2026-12-11.md#q053) 8（v2） | 8/10（v2） | 进阶 | 能查 STOPPING 并区分两类错误和拒绝结果，待补故障锁定的因果与事件取证 | 无运行证据 · [P03](practice_tasks.md#p03-取消及晚导航响应50-分钟p0) | 2026-12-12 |
| [Mission 单独重启与核对准入](../wiki/project/restart-reconciliation.md) | [Q021](../../interview/sessions/2026-12-04.md#q021) 4.5 | 4.5/10 | 进阶 | 待补核心条件 | 无运行证据 | 2026-12-05 |
| [Nav2 BT 子动作确认超时](../wiki/project/bt-ack-timeout.md) | [Q026](../../interview/sessions/2026-12-07.md#q026) 8.5 | 8.5/10 | 基础 | 部分复测或证据待补 | 有本人运行自述，个人产物待核对 | 2026-12-10 |
| [逐行读取 JSONL、筛选与坏行诊断](../wiki/engineering/jsonl-diagnostics.md) | [Q016](../../interview/sessions/2026-12-03.md#q016) 0 · [Q017](../../interview/sessions/2026-12-03.md#q017) 7 · [Q036](../../interview/sessions/2026-12-08.md#q036) 6.5 · [Q037](../../interview/sessions/2026-12-08.md#q037) 6.5 | 6.5/10 | 进阶 | 待补核心条件 | 无运行证据 · [P04](practice_tasks.md#p04-jsonl-排障工具30-分钟p1) | 2026-12-09 |
| [第二单被拒的集成验证](../wiki/engineering/integration-admission-test.md) | [Q043](../../interview/sessions/2026-12-09.md#q043) 6.5 | 6.5/10 | 进阶 | 待补核心条件 | 无运行证据 | 2026-12-10 |
| [个人联调案例与验证证据](../wiki/engineering/case-evidence.md) | [Q025](../../interview/sessions/2026-12-04.md#q025) 0（v1） · [Q049](../raw/interviews/2026-12-10.md#q049) 7（v2） | 7/10（v2） | 进阶 | 已口述 AGV 中转回调的定位与处理，去重机制与复测证据待补 | 有现场处理自述，未附可核验复测证据 | 2026-12-11 |

## 个人案例补充依据

[Q026](../../interview/sessions/2026-12-07.md#q026)（v1，8.5/10）是 AMR 仿真联调自述，包含日志定位、注入与对照验证。[Q049](../raw/interviews/2026-12-10.md#q049) 补充了独立的 AGV 工作案例，能解释回调超时后重复请求被拒的因果，复测和实际去重依据待补。
