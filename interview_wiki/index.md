# 机器人软件面试 LLM Wiki

初始化于 2026-12-10。已摄入 48 道历史问答和 7 道新版问答，覆盖 28 个知识主题。其中 8 项有口述复测通过证据，20 项保留复测缺口。截至 2026-12-11，15 项到期或逾期，4 项个人实践待开始。

当前待答为 [Q056](learning/interview_state.md#q056)。历史 v1 共 48 题，平均 5.49/10。新版 v2 共 7 题，平均 7.21/10。见 [第 50 题阶段评估](learning/stage_assessments.md#第五阶段-q041q050)。

## 学习和维护

- [掌握度](learning/mastery.md) · [薄弱点](learning/weaknesses.md) · [复习队列](learning/review_queue.md) · [动手任务](learning/practice_tasks.md)
- [维护规范](schema.md) · [更新日志](log.md) · [题号与流程状态](learning/interview_state.md)

## 原始资料

- [历史问答](raw/interviews/index.md) · [岗位样本](raw/job_descriptions/index.md) · [技术资料与简历](raw/references/index.md) · [历史实验与个人实践证据](raw/experiments/index.md)

## 近期能力

- 已复测通过：共享快照的数据竞争、unique_ptr 移动和对象寿命、QoS 可靠性和历史交付、固定地图定位中的 TF 发布权属、Linux CPU 排查、工作空间加载、TCP 分帧。
- 优先复测 Nav2 晚响应清理、启动与定位就绪、DDS 与 CLI daemon、互斥组与线程调度、单独重启后准入。已有 AGV 中转回调故障口述，复测结果与实际去重规则待补。

### 历史题目分布与成绩（v1）

| 领域 | 已完成 | 平均 |
|---|---:|---:|
| 简历与项目经历 | 3 | 5.17/10 |
| 项目技术深挖 | 10 | 5.35/10 |
| 编程与计算机基础 | 17 | 5.47/10 |
| 机器人领域专业知识 | 13 | 6.15/10 |
| 工程实践与场景题 | 5 | 4.30/10 |

## C++

- [const 引用与独立快照](wiki/cpp/const-reference-snapshot.md)。引用让调用方访问已有对象。`const` 限制经由该引用写入。按值复制可以保存当时的字段值。
- [共享快照复制与 C++ 数据竞争](wiki/cpp/snapshot-data-race.md)。读取共享对象的普通字段和另一线程写同一字段可能冲突。
- [unique_ptr 的拷贝、移动与对象寿命](wiki/cpp/unique-ptr-ownership.md)。`std::unique_ptr` 独占管理对象，用移动构造移交所有权。

## ROS 2

- [Action goal 响应与回调内等待](wiki/ros2/action-response.md)。Action 将 goal 接受、feedback、取消响应和最终 result 分为不同交互。
- [状态订阅、定向查询与装卸确认接口](wiki/ros2/mission-interfaces.md)。Topic 提供连续状态，Service 提供短请求与响应，Action 管理可反馈、可取消的长任务。
- [QoS 可靠性请求与提供](wiki/ros2/qos-reliability.md)。发布端提供可靠性，订阅端请求可靠性。涉及其他策略时也需要满足相应兼容规则。
- [QoS 持久性与晚加入读者](wiki/ros2/qos-durability.md)。Transient local 发布端为晚加入的相应读者保存样本。
- [Executor 与 Callback Group](wiki/ros2/executor-callback-groups.md)。Executor 调度工作线程。Callback Group 约束回调能否重叠。
- [DDS 域和 ROS 2 CLI daemon](wiki/ros2/dds-discovery.md)。DDS 域划分发现范围。ROS CLI daemon 为图查询保存图信息。

## 导航与定位

- [TF2 坐标统一与时间可用性](wiki/navigation/tf-frames-time.md)。比较坐标要先将它们表达在同一坐标系。TF2 变换带时间。
- [AMCL、SLAM Toolbox 与 map 到 odom](wiki/navigation/amcl-localization.md)。已知地图下用 AMCL 估计位置，建图模式用 SLAM Toolbox 建立地图。
- [AMCL 生命周期与三层就绪](wiki/navigation/readiness.md)。物理、定位、系统总就绪在项目中依次判断。
- [差速底盘轮速与原地转向](wiki/navigation/differential-drive.md)。相同轮径且忽略侧滑时，左右轮线速度的均值给出纵向速度，差值决定角速度。
- [Nav2 速度链路和运动门控](wiki/navigation/motion-guard.md)。从上游速度输出到实际底盘指令逐段定位丢失或变零的位置。

## Linux 与网络

- [Linux 持续高 CPU 进程排查](wiki/linux_network/process-cpu.md)。区分短时峰值、持续高占用和单次运行的累计 CPU 秒数。
- [ROS 2 工作空间加载与安装前缀](wiki/linux_network/workspace-overlay.md)。构建生成安装树，当前 Shell 还需要加载工作空间环境。
- [TCP 字节流与 JSON 分帧](wiki/linux_network/tcp-framing.md)。TCP 按顺序提供字节流，应用协议定义 JSON 边界。
- [TCP 发送、传输确认与业务接单](wiki/linux_network/tcp-application-ack.md)。`send()` 返回、对端 TCP ACK、调度任务接单，是三种不同的证据。

## 项目

- [AMR 单笔运输的业务闭环](wiki/project/transport-lifecycle.md)。一笔运输依次经历业务准入、到取货点、装货、到卸货点、卸货和任务终态。
- [业务准入与单执行槽](wiki/project/admission-slot.md)。任务被接受前完成准入并占用执行槽。活动任务存在时，合法且新 ID 的请求返回 BUSY。
- [会话内任务去重与快照查询](wiki/project/session-dedup.md)。任务 ID 在一个 run 内关联历史请求与快照。
- [到站停车证据与装卸窗口](wiki/project/docking.md)。Nav2 成功后进入到站检查，工位确认窗口需要独立的停车、位姿和门控证据。
- [取消受理、Nav2 晚响应与 STOPPING 终态](wiki/project/cancel-cleanup.md)。取消请求受理启动清理，清理结果决定最终 CANCELED 或 FAILED。
- [Mission 单独重启与核对准入](wiki/project/restart-reconciliation.md)。单独重启会创建新 run，会话内任务历史与业务现场状态需要分别核对。
- [Nav2 BT 子动作确认超时](wiki/project/bt-ack-timeout.md)。BT 等子动作或服务确认的预算、整段导航的预算、取消清理预算分别设置。

## 工程实践

- [逐行读取 JSONL、筛选与坏行诊断](wiki/engineering/jsonl-diagnostics.md)。使用逐行读取来限制内存占用，逐行捕获 JSON 解析错误并维持输出契约。
- [第二单被拒的集成验证](wiki/engineering/integration-admission-test.md)。通过条件同时覆盖拒绝响应、拒绝原因和原任务行为。
- [个人联调案例与验证证据](wiki/engineering/case-evidence.md)。现场案例需说明真实现象、个人责任、定位、处理与恢复判据。
