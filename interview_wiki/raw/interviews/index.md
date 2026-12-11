# 原始面试问答登记

Q001–Q048 以日期归档的实际原文为唯一来源。下表链接内包含日期、问题、原始回答、历史分项、评分理由、错误点和参考答案；关联在本表登记。v1 权重与新版 v2 分开，旧题不重评。未来新记录存放在本目录的日期文件，并在表尾追加。

## 旧日期文件快照

| 日期文件 | 已登记题数 | 原文件 SHA-256 |
|---|---:|---|
| [2026-12-01](../../../interview/sessions/2026-12-01.md) | 5 | b9fd0b44158f14606a8700738ed5f63185aab5b93d295adf5f0c103039db6dbb |
| [2026-12-02](../../../interview/sessions/2026-12-02.md) | 7 | 74e1129976563d8d219d0f0fcb9e8a0f72d44d1c0117e2beb4092e7347e823e4 |
| [2026-12-03](../../../interview/sessions/2026-12-03.md) | 8 | bbfa4d0d7fbc89e95cd7be058673ca322e9100eefb40712aa03eede1fc3c58b6 |
| [2026-12-04](../../../interview/sessions/2026-12-04.md) | 5 | 073edef448b97fadd9c7ba421f74415c3c23d3e117ca7f55cd630f67053a469a |
| [2026-12-07](../../../interview/sessions/2026-12-07.md) | 5 | d9f86687e33fdb4c2d9582da4f50f645b9db3592fc927bde7af4ae895ea9644d |
| [2026-12-08](../../../interview/sessions/2026-12-08.md) | 10 | 45d19918d92044c65ad3065d14ce248ac7d8897994eda3a9c59a5c44b5c5400a |
| [2026-12-09](../../../interview/sessions/2026-12-09.md) | 5 | 526a9a32122ef577e1cdee54cbc67ed26b05eef0785195a38648b5bbcec7f5c4 |
| [2026-12-10](../../../interview/sessions/2026-12-10.md) | 3 | 8301c6431cdec10fd592ebba5f9b47c8bcb65203fd6b24be05996d90ca130dda |

## 逐题记录

| ID 与原始问答 | 日期 | 原评分 | 主考知识页及关联 |
|---|---|---:|---|
| [Q001](../../../interview/sessions/2026-12-01.md#q001) | 2026-12-01 | 7/10（v1） | [AMR 单笔运输的业务闭环](../../wiki/project/transport-lifecycle.md) · [个人联调案例与验证证据](../../wiki/engineering/case-evidence.md) |
| [Q002](../../../interview/sessions/2026-12-01.md#q002) | 2026-12-01 | 6/10（v1） | [业务准入与单执行槽](../../wiki/project/admission-slot.md) |
| [Q003](../../../interview/sessions/2026-12-01.md#q003) | 2026-12-01 | 4.5/10（v1） | [Action goal 响应与回调内等待](../../wiki/ros2/action-response.md) |
| [Q004](../../../interview/sessions/2026-12-01.md#q004) | 2026-12-01 | 8/10（v1） | [状态订阅、定向查询与装卸确认接口](../../wiki/ros2/mission-interfaces.md) |
| [Q005](../../../interview/sessions/2026-12-01.md#q005) | 2026-12-01 | 7.5/10（v1） | [到站停车证据与装卸窗口](../../wiki/project/docking.md) |
| [Q006](../../../interview/sessions/2026-12-02.md#q006) | 2026-12-02 | 8.5/10（v1） | [const 引用与独立快照](../../wiki/cpp/const-reference-snapshot.md) |
| [Q007](../../../interview/sessions/2026-12-02.md#q007) | 2026-12-02 | 0/10（v1） | [共享快照复制与 C++ 数据竞争](../../wiki/cpp/snapshot-data-race.md) |
| [Q008](../../../interview/sessions/2026-12-02.md#q008) | 2026-12-02 | 8/10（v1） | [状态订阅、定向查询与装卸确认接口](../../wiki/ros2/mission-interfaces.md) |
| [Q009](../../../interview/sessions/2026-12-02.md#q009) | 2026-12-02 | 0/10（v1） | [QoS 持久性与晚加入读者](../../wiki/ros2/qos-durability.md) |
| [Q010](../../../interview/sessions/2026-12-02.md#q010) | 2026-12-02 | 0/10（v1） | [QoS 可靠性请求与提供](../../wiki/ros2/qos-reliability.md) |
| [Q011](../../../interview/sessions/2026-12-02.md#q011) | 2026-12-02 | 8.5/10（v1） | [TF2 坐标统一与时间可用性](../../wiki/navigation/tf-frames-time.md) |
| [Q012](../../../interview/sessions/2026-12-02.md#q012) | 2026-12-02 | 2/10（v1） | [AMCL、SLAM Toolbox 与 map 到 odom](../../wiki/navigation/amcl-localization.md) |
| [Q013](../../../interview/sessions/2026-12-03.md#q013) | 2026-12-03 | 7/10（v1） | [TF2 坐标统一与时间可用性](../../wiki/navigation/tf-frames-time.md) |
| [Q014](../../../interview/sessions/2026-12-03.md#q014) | 2026-12-03 | 0/10（v1） | [Linux 持续高 CPU 进程排查](../../wiki/linux_network/process-cpu.md) |
| [Q015](../../../interview/sessions/2026-12-03.md#q015) | 2026-12-03 | 6.5/10（v1） | [ROS 2 工作空间加载与安装前缀](../../wiki/linux_network/workspace-overlay.md) |
| [Q016](../../../interview/sessions/2026-12-03.md#q016) | 2026-12-03 | 0/10（v1） | [逐行读取 JSONL、筛选与坏行诊断](../../wiki/engineering/jsonl-diagnostics.md) |
| [Q017](../../../interview/sessions/2026-12-03.md#q017) | 2026-12-03 | 7/10（v1） | [逐行读取 JSONL、筛选与坏行诊断](../../wiki/engineering/jsonl-diagnostics.md) |
| [Q018](../../../interview/sessions/2026-12-03.md#q018) | 2026-12-03 | 7.5/10（v1） | [取消受理、Nav2 晚响应与 STOPPING 终态](../../wiki/project/cancel-cleanup.md) |
| [Q019](../../../interview/sessions/2026-12-03.md#q019) | 2026-12-03 | 0/10（v1） | [取消受理、Nav2 晚响应与 STOPPING 终态](../../wiki/project/cancel-cleanup.md) |
| [Q020](../../../interview/sessions/2026-12-03.md#q020) | 2026-12-03 | 8/10（v1） | [会话内任务去重与快照查询](../../wiki/project/session-dedup.md) |
| [Q021](../../../interview/sessions/2026-12-04.md#q021) | 2026-12-04 | 4.5/10（v1） | [Mission 单独重启与核对准入](../../wiki/project/restart-reconciliation.md) |
| [Q022](../../../interview/sessions/2026-12-04.md#q022) | 2026-12-04 | 8/10（v1） | [差速底盘轮速与原地转向](../../wiki/navigation/differential-drive.md) |
| [Q023](../../../interview/sessions/2026-12-04.md#q023) | 2026-12-04 | 0/10（v1） | [Nav2 速度链路和运动门控](../../wiki/navigation/motion-guard.md) |
| [Q024](../../../interview/sessions/2026-12-04.md#q024) | 2026-12-04 | 8/10（v1） | [AMCL、SLAM Toolbox 与 map 到 odom](../../wiki/navigation/amcl-localization.md) |
| [Q025](../../../interview/sessions/2026-12-04.md#q025) | 2026-12-04 | 0/10（v1） | [个人联调案例与验证证据](../../wiki/engineering/case-evidence.md) |
| [Q026](../../../interview/sessions/2026-12-07.md#q026) | 2026-12-07 | 8.5/10（v1） | [Nav2 BT 子动作确认超时](../../wiki/project/bt-ack-timeout.md) · [个人联调案例与验证证据](../../wiki/engineering/case-evidence.md) |
| [Q027](../../../interview/sessions/2026-12-07.md#q027) | 2026-12-07 | 7.5/10（v1） | [unique_ptr 的拷贝、移动与对象寿命](../../wiki/cpp/unique-ptr-ownership.md) |
| [Q028](../../../interview/sessions/2026-12-07.md#q028) | 2026-12-07 | 0/10（v1） | [unique_ptr 的拷贝、移动与对象寿命](../../wiki/cpp/unique-ptr-ownership.md) |
| [Q029](../../../interview/sessions/2026-12-07.md#q029) | 2026-12-07 | 9.5/10（v1） | [ROS 2 工作空间加载与安装前缀](../../wiki/linux_network/workspace-overlay.md) |
| [Q030](../../../interview/sessions/2026-12-07.md#q030) | 2026-12-07 | 8/10（v1） | [Nav2 速度链路和运动门控](../../wiki/navigation/motion-guard.md) |
| [Q031](../../../interview/sessions/2026-12-08.md#q031) | 2026-12-08 | 8.5/10（v1） | [AMCL、SLAM Toolbox 与 map 到 odom](../../wiki/navigation/amcl-localization.md) |
| [Q032](../../../interview/sessions/2026-12-08.md#q032) | 2026-12-08 | 10/10（v1） | [QoS 可靠性请求与提供](../../wiki/ros2/qos-reliability.md) |
| [Q033](../../../interview/sessions/2026-12-08.md#q033) | 2026-12-08 | 9.5/10（v1） | [QoS 持久性与晚加入读者](../../wiki/ros2/qos-durability.md) |
| [Q034](../../../interview/sessions/2026-12-08.md#q034) | 2026-12-08 | 2/10（v1） | [Executor 与 Callback Group](../../wiki/ros2/executor-callback-groups.md) |
| [Q035](../../../interview/sessions/2026-12-08.md#q035) | 2026-12-08 | 9.5/10（v1） | [Linux 持续高 CPU 进程排查](../../wiki/linux_network/process-cpu.md) |
| [Q036](../../../interview/sessions/2026-12-08.md#q036) | 2026-12-08 | 6.5/10（v1） | [逐行读取 JSONL、筛选与坏行诊断](../../wiki/engineering/jsonl-diagnostics.md) |
| [Q037](../../../interview/sessions/2026-12-08.md#q037) | 2026-12-08 | 6.5/10（v1） | [逐行读取 JSONL、筛选与坏行诊断](../../wiki/engineering/jsonl-diagnostics.md) |
| [Q038](../../../interview/sessions/2026-12-08.md#q038) | 2026-12-08 | 6.5/10（v1） | [取消受理、Nav2 晚响应与 STOPPING 终态](../../wiki/project/cancel-cleanup.md) |
| [Q039](../../../interview/sessions/2026-12-08.md#q039) | 2026-12-08 | 0/10（v1） | [AMCL 生命周期与三层就绪](../../wiki/navigation/readiness.md) |
| [Q040](../../../interview/sessions/2026-12-08.md#q040) | 2026-12-08 | 10/10（v1） | [共享快照复制与 C++ 数据竞争](../../wiki/cpp/snapshot-data-race.md) |
| [Q041](../../../interview/sessions/2026-12-09.md#q041) | 2026-12-09 | 0/10（v1） | [TCP 字节流与 JSON 分帧](../../wiki/linux_network/tcp-framing.md) |
| [Q042](../../../interview/sessions/2026-12-09.md#q042) | 2026-12-09 | 2/10（v1） | [TCP 发送、传输确认与业务接单](../../wiki/linux_network/tcp-application-ack.md) |
| [Q043](../../../interview/sessions/2026-12-09.md#q043) | 2026-12-09 | 6.5/10（v1） | [第二单被拒的集成验证](../../wiki/engineering/integration-admission-test.md) |
| [Q044](../../../interview/sessions/2026-12-09.md#q044) | 2026-12-09 | 9/10（v1） | [AMCL 生命周期与三层就绪](../../wiki/navigation/readiness.md) |
| [Q045](../../../interview/sessions/2026-12-09.md#q045) | 2026-12-09 | 7.5/10（v1） | [Executor 与 Callback Group](../../wiki/ros2/executor-callback-groups.md) |
| [Q046](../../../interview/sessions/2026-12-10.md#q046) | 2026-12-10 | 0/10（v1） | [DDS 域和 ROS 2 CLI daemon](../../wiki/ros2/dds-discovery.md) |
| [Q047](../../../interview/sessions/2026-12-10.md#q047) | 2026-12-10 | 10/10（v1） | [unique_ptr 的拷贝、移动与对象寿命](../../wiki/cpp/unique-ptr-ownership.md) |
| [Q048](../../../interview/sessions/2026-12-10.md#q048) | 2026-12-10 | 9.5/10（v1） | [TCP 字节流与 JSON 分帧](../../wiki/linux_network/tcp-framing.md) |
| [Q049](2026-12-10.md#q049) | 2026-12-10 | 7/10（v2） | [个人联调案例与验证证据](../../wiki/engineering/case-evidence.md) |
| [Q050](2026-12-10.md#q050) | 2026-12-10 | 6/10（v2） | [取消受理、Nav2 晚响应与 STOPPING 终态](../../wiki/project/cancel-cleanup.md) |
| [Q051](2026-12-11.md#q051) | 2026-12-11 | 7.5/10（v2） | [AMCL 生命周期与三层就绪](../../wiki/navigation/readiness.md) |
| [Q052](2026-12-11.md#q052) | 2026-12-11 | 6/10（v2） | [DDS 域和 ROS 2 CLI daemon](../../wiki/ros2/dds-discovery.md) |
| [Q053](2026-12-11.md#q053) | 2026-12-11 | 8/10（v2） | [取消受理、Nav2 晚响应与 STOPPING 终态](../../wiki/project/cancel-cleanup.md) |
| [Q054](2026-12-11.md#q054) | 2026-12-11 | 8.5/10（v2） | [Executor 与 Callback Group](../../wiki/ros2/executor-callback-groups.md) |
| [Q055](2026-12-11.md#q055) | 2026-12-11 | 7.5/10（v2） | [业务准入与单执行槽](../../wiki/project/admission-slot.md) |
