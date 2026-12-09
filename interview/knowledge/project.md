# 简历与项目

## Q001 项目介绍与单笔运输闭环

请用 2～3 分钟介绍你简历里的工业 AMR 项目。以一笔正常的仓储搬运任务为主线，讲清它解决了什么问题、任务如何从下发走到完成，以及你在其中实际负责了什么。

### 面试参考回答

这是一个单台差速 AMR 的仓储运输仿真项目。它解决的是怎么把从取货点到卸货点的搬运做成一笔可跟踪、可取消的业务任务，中间的装货和卸货也有明确的交接。

比如从 A01 搬到 B01，上游向 `/mission/execute_transport` 提交任务。任务节点检查站点和系统就绪状态，接受后由 C++ 状态机维护阶段，ROS 2 适配层向 Nav2 发送第一段 `NavigateToPose`。到 A01 后，任务节点核对位姿和停车情况，确认运动许可关闭，然后开放装货确认。收到装货成功才启动第二段导航。B01 到站后再做一次停车检查，收到卸货成功才返回整单完成。上游在执行中可以收反馈、发取消请求。

我做的是系统集成，主要把 Nav2、底盘控制、里程计接到任务流程里，通过 Action 提交和反馈任务，通过 Service 确认装卸。项目有 30 笔独立的正常运输仿真记录，可以用它们说明这条闭环的验证结果。

### 核心知识点

面试官通过这道题看你能否说清模块边界。业务 Action 管整笔运输，Nav2 Action 管一段导航，装卸 Service 负责确认当前工位操作。代码用 TF 检查当前位置和朝向，用新鲜里程计检查持续低速，用运动门控状态确认许可关闭。三个条件同时满足时，状态机开放装卸窗口。

简历中的 30/30 来自独立正常运输仿真。75/75 是场景回归的语义断言通过数，其中包含预期取消、失败和中断。口述验证结果时要说明样本和场景。

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 中的 `MissionNode` 接收业务 Action，由 `send_nav()` 异步下发导航目标，`observation()` 收集位姿、停车和运动许可状态。构建出的节点可执行文件名为 `mission_manager`。
- [`mission_core.cpp`](../../src/amr_mission/src/mission_core.cpp) 中的 `tick()` 决定何时开放装卸窗口，`confirm()` 处理对应的装卸确认，卸货确认成功触发整单完成。
- 默认站点和历史验证结果见 [站点配置](../../src/amr_mission/config/stations.yaml) 和 [验证记录](../../docs/validation.md)。

### 常见错误

- 把一次 Nav2 到达当作整笔搬运完成，遗漏到站和停稳依据以及独立装卸确认。
- 把抽象职责或仿真结果表述成可独立证明的个人工作或真机成果。

[完整原始面试记录](../sessions/2026-12-01.md#q001)

## Q002 同时提交与任务准入

如果两笔不同 `task_id` 的有效搬运请求几乎同时到达 `/mission/execute_transport`，当前项目是怎么保证只有一笔进入执行的？请结合代码说明。

### 面试参考回答

这套项目在 Action 的 goal 回调里就占住了执行槽。两个请求几乎同时到达时，`main()` 里的 `rclcpp::spin()` 用单线程 Executor 逐个处理回调。先处理的请求调用 `MissionCore::admit()`，检查当前没有活动任务、系统满足准入条件，然后在这次调用里就把状态设成 `Pending`。做到这一步，goal 回调才返回接受。

下一笔不同 ID 的有效请求再进入 `admit()` 时，只要上一笔仍在执行，它就会读到 `active() == true`。即使前一笔还在 `Pending`，也已经占槽。Core 返回 `Busy`，Action Server 拒绝这个 goal。

### 核心知识点

这道题考的是“检查状态”和“修改状态”之间会不会插进另一次检查。当前实现依靠适配层串行调用 `MissionCore`。如果两个执行路径以后真的可以并发进入 `admit()`，就需要保证整段检查和写入不可交错。仅把状态字段改成原子类型，分开读取和赋值，仍可能让两个请求都通过检查。

`active()` 覆盖 `Pending` 等中间状态，也覆盖 `Stopping`。进入终态后，`hold()`、就绪、停车与运动许可状态仍可能挡住新任务。

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 的业务 goal 回调同步调用 `core_->admit()`，`main()` 使用 `rclcpp::spin()`。
- [`mission_core.cpp`](../../src/amr_mission/src/mission_core.cpp) 的 `active()` 和 `admit()` 定义判忙与状态写入。
- [`core_tests.cpp`](../../src/amr_mission/test/core_tests.cpp) 的 T06 用例在任务活跃时提交另一个 ID，断言返回 `Busy`。该用例顺序调用领域核心，验证了判忙规则。

### 常见错误

- 只描述状态机判忙，遗漏两个回调的串行执行和状态写入时机。
- 以为必须开始导航才占槽，或认为每次接单前都要回到 `IDLE`。
- 将 T06 的顺序核心测试描述成真实 ROS 2 并发压测。

[完整原始面试记录](../sessions/2026-12-01.md#q002)

## Q005 里程计过期与到站检查

如果 Nav2 已经返回到达 A01 成功，但 `/odom` 在到站检查时停止更新，本项目应该怎样处理这次到站？请结合状态机说明。

### 面试参考回答

Nav2 返回到达 A01 成功后，任务状态从 `ToPickup` 进入 `DockPickup`，并请求关闭运动门控。要进入 `WaitLoad`，必须同时确认 TF 位姿在站点容差内、里程计证明车持续静止，以及运动门控确实已关闭。

当 `/odom` 过期时，最后一次读到的零速度已经不能证明车现在停稳，任务不会因此开放装货窗口。如果整体仍就绪，到站检查会继续到它的阶段时限，默认是 3 秒仿真时间或 5 秒单调墙钟，任一达到即触发到站失败。完整系统也会把里程计过期计入就绪；如果先收到就绪丢失，会提前以 `NOT_READY` 进入 `STOPPING`。如果清理时仍拿不到停车证据，在默认 5 秒单调墙钟限期后返回 `FAILED` 和 `STOP_NOT_CONFIRMED`，并锁定故障。

### 核心知识点

区分位置证据、运动证据和许可状态。TF 回答车是否在站点位姿容差内，最近的里程计回答车是否持续低于速度阈值，guard 状态回答速度指令的转发许可是否已经关闭。项目要求持续低速至少 0.5 秒，还检查最新消息的接收时间和 ROS 时间戳。刚停更且尚在新鲜度阈值内时，最后一帧仍可能有效，一旦过期就必须撤回其作为停车证据的资格。

同一次故障可能先触发全局就绪检查，也可能先触发阶段时限。进入 `STOPPING` 后切换到有界清理，通过停车证据则以原失败原因结束，停车仍不明且无残留导航或 enable 请求时则报 `STOP_NOT_CONFIRMED`。

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 的 odom 回调跟踪连续低速区间，`observation()` 汇总 `stopped`、`docked` 和 `guard_disabled`。
- [`mission_core.cpp`](../../src/amr_mission/src/mission_core.cpp) 的 `nav_result()` 转入到站检查，`tick()` 按就绪、到站、停机清理条件推进状态。
- [就绪监控](../../src/amr_bringup/scripts/readiness_monitor) 把里程计过期计入 `/system/ready`。默认到站与停机时限在 [`Limits`](../../src/amr_mission/include/amr_mission/mission_core.hpp) 中定义。

### 常见错误

- 直接把 Nav2 到达成功当成可以装货。
- 用旧的零速度帧证明机器人当前停稳。
- 只描述阶段超时，遗漏全局就绪丢失可能提前触发失败和清理。
- 把停止请求或作用中止与已获得停车证据混为一谈。

[完整原始面试记录](../sessions/2026-12-01.md#q005)

## Q018 取消受理与业务终态

`task_cli cancel` 显示取消请求已被接受后，上游能直接把运输任务标记为 `CANCELED` 吗？请结合当前项目说明。

### 面试参考回答

不能。取消回调受理请求时，Core 已经把业务状态置为 `STOPPING`，同时排队关闭运动许可。如果当时有活动导航，还会安排定向取消。ROS 适配层之后由 `drain()` 处理这些 Effect。

任务要等 Nav2 目标终结、确认没有未清理的导航或开闸请求，再确认运动门控已关闭，而且新鲜里程计证明车持续静止，才会进入 `CANCELED`。默认清理时限是 5 秒单调墙钟，超时会返回 `FAILED` 并锁定故障。上游应该等业务 Action 的最终结果，或用任务 ID 查询。

### 核心知识点

受理请求是开始取消流程，`STOPPING` 是清理过程，`CANCELED` 是清理成功后的业务终态。项目把内部状态决策放在 `MissionCore`，外部 ROS 请求交给 `MissionNode::drain()`。停车证据与下游 Action 终结各自有独立检查。

### 项目中的应用

`cancel()` 同步调用 `stop()`，后者写入 `Stopping` 并生成 Effect。`MissionNode::drain()` 执行异步撤权与定向取消，并按终态返回业务 Action 结果。T07 用例分别推进导航结果和车辆停车，验证两项条件都要到齐。[任务核心](../../src/amr_mission/src/mission_core.cpp) · [ROS 适配层](../../src/amr_mission/src/mission_node.cpp) · [领域测试](../../src/amr_mission/test/core_tests.cpp)

### 常见错误

- 把取消请求获接受当成业务任务已取消。
- 认为 `drain()` 才修改 Core 的任务状态。
- 只等待取消响应，遗漏下游终态与停车证据。

[完整原始面试记录](../sessions/2026-12-03.md#q018)

## Q019 迟到的 Nav2 接受响应

如果运输任务已经进入 `STOPPING`，之前发给 Nav2 的 goal 这时才返回“已接受”，当前项目会怎样处理这个迟到的响应？请结合代码说明。

### 面试参考回答

这条响应说明 Nav2 已经接收了之前发出的目标。即使业务任务已经进入 `STOPPING`，项目也会处理这条响应。ROS 适配层先保存 goal handle，再调用 `MissionCore::nav_response()`。如果响应与当前导航代次相符，Core 会清掉 `pending_` 并把 `nav_active_` 设为 true。发现任务已在 `STOPPING`，就生成 `CancelNav`。

随后 `drain()` 使用这个 handle 调用 `async_cancel_goal()`，只取消该目标。业务任务继续留在清理阶段，等下游最终结果和停车条件满足后再结束。

### 核心知识点

关键是区分“还没收到接受响应”和“服务器没有收到目标”。发出目标但没收到响应时，Nav2 是否会执行还不确定。晚到的成功接受把这份不确定性变成了一个已知目标。保留 handle 才能对它定向取消，关闭速度转发许可只负责运动门控。

### 项目中的应用

`MissionNode::send_nav()` 的 `goal_response_callback` 保存 handle 并通知 Core。`MissionCore::nav_response()` 在 `Stopping` 下产生迟到清理的 `CancelNav` Effect，`drain()` 消费它。已有 ROS 2 集成测试人为延迟接受通知并检查取消结果和门控状态。[响应回调](../../src/amr_mission/src/mission_node.cpp) · [状态机](../../src/amr_mission/src/mission_core.cpp) · [集成测试](../../src/amr_mission/test/test_ros_integration.py)

### 常见错误

- 进入 `STOPPING` 后直接忽略迟到接受响应。
- 认为发送超时代表服务端没有接收目标。
- 将定向取消的请求获接受当作下游目标已终结。

[完整原始面试记录](../sessions/2026-12-03.md#q019)

## Q020 会话内运输请求去重

在同一个 Mission 进程会话中，调度端因为没收到响应，重发了一条已经被系统接受过、内容完全相同的运输请求。项目会再执行一次吗？请结合 `task_id` 说明。

### 面试参考回答

同一个 Mission 会话内不会再执行一次。`MissionCore::admit()` 在首次接受时把任务写到以 `task_id` 为键的 `history_`。收到重发的请求后，先用同一个 ID 查这个表，再比较取货站和卸货站。两者都相同就按 `DUPLICATE_TASK` 拒绝；同一 ID 对应了不同站点就按 `TASK_ID_CONFLICT` 拒绝。

原任务执行中或已经结束，重复请求都会被识别。上游如果不知道原任务状态，可以用这个 ID 查询 `/mission/get_transport`。

### 核心知识点

去重检查发生在任务准入时，已接受的 ID 当场写入会话内历史表。下游动作是否已开始不影响这条判断。重复提交的处理结果、原任务业务状态是两份信息，分别是新请求的拒绝和旧任务的查询结果。

### 项目中的应用

`MissionCore::admit()` 先查 `history_`，按相同 ID 的站点判定重复或冲突。`find()` 返回活动或历史快照。T05 验证任务执行中及终态后都能识别重复。[任务核心](../../src/amr_mission/src/mission_core.cpp) · [历史表定义](../../src/amr_mission/include/amr_mission/mission_core.hpp) · [去重测试](../../src/amr_mission/test/core_tests.cpp)

### 常见错误

- 把 `history_` 当成待执行任务队列。
- 用 ROS 2 goal UUID 代替业务 `task_id` 判断重发。
- 只判断执行中重复，遗漏已终态任务仍保留 ID。

[完整原始面试记录](../sessions/2026-12-03.md#q020)

## Q021 单独重启 Mission 后的任务恢复边界

假设单独重启了 `mission_manager`，Gazebo 世界没有重建，上游也还没查到上一单的终态。此时能直接重发同一个 `task_id` 继续搬运吗？请结合项目的启动行为说明。

### 面试参考回答

不能直接重发续跑。`mission_manager` 重启会生成新的 `run_id` 和新的任务状态机。去重用的 `history_` 原来在进程内存中，新会话不会从 JSONL 里恢复它。用旧 ID 查不到，只能说明新会话没有这条记录，上一单是否已经取货、卸货或停下来还得核对。

在题设里 Gazebo 世界沿用原来的，单独启动的 `reset_world_empty` 默认是 `false`。新节点的载货状态是 `UNKNOWN`，任务槽即使显示 `IDLE`，系统依然在 `HOLD`，因此会拒绝有效的运输请求。项目只有在明确启动空载新世界、并通过就绪、停车和门控检查后，才会自动核对为空载。

我会先查看原 `run_id` 对应的事件日志和调度记录，核实旧导航是否已经终结、机器人是否停车以及货物实际在哪儿。下游状态确认清楚后，在系统就绪、停车且运动门控关闭时，可以用 `/mission/reconcile_load` 核对货物。旧单如何补偿或重新派发由调度根据核对结果决定，项目没有自动续跑。

### 核心知识点

这道题考查重启时业务记录、下游动作与实物状态的边界。会话内去重只覆盖当前 `history_`。JSONL 用于追溯，新进程没有回放恢复逻辑。`IDLE` 表示新任务槽为空，`HOLD` 表示准入条件尚未满足。货物核对只更新当前载货状态，若核对为 `LOADED`，新运输仍受 `HOLD` 限制。旧导航的终态需要从原会话和下游单独确认。

### 项目中的应用

`MissionNode` 构造时创建新会话，默认关闭空载自动核对。`MissionCore::hold()` 检查载货等条件，`admit()` 据此拒绝有效请求，`find()` 仅查询当前会话。T16 覆盖新 Core 的 HOLD、拒单、旧 ID 查询为空和空载核对。[任务节点](../../src/amr_mission/src/mission_node.cpp) · [准入和核对实现](../../src/amr_mission/src/mission_core.cpp) · [T16](../../src/amr_mission/test/core_tests.cpp) · [架构说明](../../docs/architecture.md)

### 常见错误

- 把重启后的 `IDLE` 当成可以接单。
- 把旧 ID 查询为空当成任务从未执行。
- 把 JSONL 追溯日志当成自动恢复机制，或用载货核对替代对旧导航终态的确认。

[完整原始面试记录](../sessions/2026-12-04.md#q021)

## Q025 个人联调贡献与验证证据

你提到自己负责把 Nav2、里程计和机器人控制集成起来。请选一次你实际参与的联调，讲清当时遇到了什么问题、你怎么定位、亲自做了什么，以及最后怎么验证。

### 面试参考回答

可以用这段口述结构整理实际经历。

> 当时我在联调〔任务或模块〕，运行到〔具体步骤〕时出现〔看到的现象〕。我先看了〔日志、状态或话题〕，发现〔证据〕，于是把问题范围缩小到〔模块〕。我亲自做的是〔检查、改动或复测〕。最后我用同样的输入重跑，检查〔可观察的结果〕，确认〔我验证过的结论〕。

以项目已有的 Nav2 行为树超时为例，导航目标被接受后，行为树曾报告等待子动作接受确认超时。测试将子动作接受响应延迟约 120 ms，用真实 `bt_navigator` 重放同一个导航请求。旧的 20 ms 等待预算下导航中止，配置改为 1000 ms 后，该用例完成了规划和跟踪。这个例子说明可以用日志和同条件复测说清项目处理过程。现有记录未确认你个人参与了其中哪一步。

### 核心知识点

技术面试问个人案例，主要看三项可追问的证据。现象要具体到业务或日志，定位要说明看到什么才缩小范围，结果要能用一次复测核对。个人贡献也可以是找到证据、修改配置或验证别人提交的修复，前提是准确交代自己的实际动作。已有仓库测试记录可支持项目结论，个人参与仍须由本人补充。

### 项目中的应用

示例的 `default_server_timeout` 是 BT 等待内部响应的预算。已有集成用例对照旧 20 ms 和现配置，明确断言旧配置的 Action 中止与超时日志，以及配置修正后的成功和子动作执行次数。它支持这个可控场景中的流程结论。[配置](../../src/amr_navigation/config/nav2.yaml#L77) · [对照测试](../../src/amr_navigation/test/test_bt_acknowledgement.py#L77) · [历史验证记录](../../docs/validation.md#L39)

### 常见错误

- 只说负责集成和保证稳定，缺少一项可指出的个人动作。
- 用项目整体指标代替一次验证的条件和结果。
- 项目资料能证实某项修复存在，但不能单独证明个人参与。

[完整原始面试记录](../sessions/2026-12-04.md#q025)

## Q026 Nav2 子动作确认超时的联调验证

回想这个 AMR 项目里你亲自做过的一次验证。你当时执行了什么操作，又从哪里看到结果？

### 面试参考回答

当时外层导航目标被 Nav2 接受了，但机器人没开始移动。我查 `bt_navigator` 日志，看到行为树等待子动作的 goal 接受响应超时，于是去核对 `default_server_timeout`，旧值是 20 ms。

为验证是不是这一步卡住，我人为延迟子动作的接受响应。我那次复测描述的延迟是约 150 ms，在 20 ms 的等待预算下复现了确认超时。随后把等待预算改为 1000 ms，再发导航请求，导航能够正常执行。这个对照支持原预算不足以覆盖注入的响应延迟。具体的通过证据可以用实际记录中的导航终态或路径跟踪结果说明。

### 核心知识点

外层 `/navigate_to_pose` 接受、BT 等待内部子动作接受、整段导航执行终止是三个时点。故障注入减慢子动作接受响应，对照只改变 BT 等待预算，可以验证这段确认链对延迟的处理。一次注入实验的结论取决于复测条件。`default_server_timeout` 的单位是 ms，180 s 仿真导航时限独立设置。行为树集成测试的成功覆盖命令链流程，物理行驶效果需从实际仿真证据核对。

### 项目中的应用

`nav2.yaml` 中 `default_server_timeout` 当前是 1000 ms。仓库对照测试使用真实 `bt_navigator`、可控假规划器与跟踪器。假服务将 goal 接受延迟约 120 ms，旧 20 ms 组断言导航中止并记录确认超时，新配置组断言导航成功且规划、跟踪各执行一次。此处静态核对源码及历史验证。[配置](../../src/amr_navigation/config/nav2.yaml#L77) · [注入延迟](../../src/amr_navigation/test/test_bt_acknowledgement.py#L47) · [结果断言](../../src/amr_navigation/test/test_bt_acknowledgement.py#L100) · [验证记录](../../docs/validation.md#L39)

### 常见错误

- 把子动作接受响应的延迟、BT 等待上限和整段导航耗时混称为超时。
- 混用口述复测和仓库自动回归中的延迟数值。
- 用可控假子动作的成功结论代替物理运动验证。

[完整原始面试记录](../sessions/2026-12-07.md#q026)

## Q038 取消终态与未决的 Nav2 goal

Mission 已受理取消请求，机器人已停稳，运动门控也已关闭，但先前发给 Nav2 的 goal 仍未收到接受或拒绝响应。此时上游查询任务，你会报告 `CANCELED` 吗？请结合项目说明理由。

### 面试参考回答

现在不能报告 `CANCELED`。清理预算未耗尽时会查到 `STOPPING`。机器人确实已经停稳，运动许可也关闭了，但这两项只能说明运动侧的条件满足。Nav2 尚未回复，目标仍然是 `pending`，服务端可能随后接受它。

接下来如果 Nav2 拒绝目标，未决状态就可以清掉，所有清理条件满足后进入 `CANCELED`。如果 Nav2 晚接受，Mission 会用返回的 handle 发定向取消，等 Nav2 目标真正终结后，再检查是否可以结束业务任务。若清理预算耗尽时目标仍未决，项目返回 `FAILED`，错误码是 `CANCEL_NOT_CONFIRMED`，同时锁定故障。

### 核心知识点

`unresolved_nav()` 是 `pending_ || nav_active_`。Goal 响应先消除“是否已经接受”的不确定性，接受会让目标从 pending 进入 active，拒绝则无活动目标。`STOPPING` 完成条件还要求无待完成的使能请求、车辆停稳且门控关闭。清理采用默认 5 秒单调墙钟时限。

### 项目中的应用

`nav_response()` 保留晚接受的清理责任，`MissionNode` 先保存 handle，再由 `drain()` 定向取消。`tick()` 的 `Stopping` 分支检查全部清理条件，`find()` 返回查询时的活动或历史快照。T08 覆盖清理超时以及失败后仍处理晚接受目标。[目标响应](../../src/amr_mission/src/mission_core.cpp#L159) · [保存 handle](../../src/amr_mission/src/mission_node.cpp#L529) · [清理与查询](../../src/amr_mission/src/mission_core.cpp#L400) · [T08](../../src/amr_mission/test/core_tests.cpp#L38)

### 常见错误

- 把停稳和门控关闭当成下游 Action 已终结。
- 把所有 goal 响应都当成目标已经结束。
- 把取消未确认的错误码当成一个独立的任务状态。

[完整原始面试记录](../sessions/2026-12-08.md#q038)

## Q039 AMCL 生命周期与定位就绪判据

在固定地图模式下，`ros2 node list` 已经能看到 `/amcl`，但项目的定位就绪信号一直是 `false`。你会如何确认 AMCL 的生命周期状态和定位是否真的就绪？

### 面试参考回答

我会先执行 `ros2 lifecycle get /amcl`，确认 AMCL 是否处于 `active`。如果还没激活，再查 `/map_server` 的生命周期以及 `/system/physical_ready` 和启动协调器日志。这个项目先等仿真时钟、传感器、控制器与局部 TF 就绪，然后依次配置并激活 `map_server`、AMCL。

如果 AMCL 已经 active，我会看 `/diagnostics` 里的 `system/readiness`。定位侧要看到有效的 `/map`、已建立的 `/amcl_pose`，还要能查到新鲜的 `map → base_footprint`。项目检查 AMCL 位姿协方差是否有限以及 x、y 方差是否低于阈值。如果诊断是 `AMCL not initialized`，就往初始位姿、激光和相关 TF 查。如果报 `TF stale`，再检查变换时间和 `/clock`。项目等定位就绪后才继续启用 Nav2 控制器和后续节点。

### 核心知识点

可发现、生命周期激活、定位输出有效分别有不同的观测方式。`/system/localization_ready` 继承物理就绪检查，再检查地图、AMCL 估计和全局 TF；`/system/ready` 在此基础上还要求各生命周期状态为 active 且查询结果未过期。诊断应根据具体未通过的条件定位，不宜把定位迟迟未就绪直接归因给单个节点。

### 项目中的应用

`readiness_monitor` 从 `/amcl_pose` 的协方差设置 AMCL 初始化标记，检查 `map → base_footprint` 的最新变换及时间戳，并发布定位状态和诊断。`lifecycle_coordinator` 按节点顺序迁移，并在启动 `controller_server` 前等待定位状态为真。[AMCL 位姿检查](../../src/amr_bringup/scripts/readiness_monitor#L88) · [定位与总就绪条件](../../src/amr_bringup/scripts/readiness_monitor#L150) · [协调顺序](../../src/amr_bringup/scripts/lifecycle_coordinator#L117)

### 常见错误

- 用 `ros2 node list` 代替生命周期查询。
- 看到 AMCL active 后就推断定位就绪。
- 只确认 TF 存在，漏掉变换时间戳。

[完整原始面试记录](../sessions/2026-12-08.md#q039)

## Q044 AMCL 激活后的定位就绪排查

在固定地图模式下，你已经确认 `/amcl` 的生命周期状态为 `active`，但 `/system/localization_ready` 仍为 `false`。你会查看哪些运行时证据，定位具体是哪项就绪条件没满足？

### 面试参考回答

我先看 `/diagnostics` 的 `system/readiness`，同时读 `/system/physical_ready`。如果物理就绪为 `false`，我按诊断检查 `/clock` 是否推进，`/scan`、`/imu`、`/odom` 是否持续更新且时间戳有效，以及控制器和局部 TF。

物理条件满足后，我看定位侧的具体报错。`map missing` 就验证 `/map` 的尺寸和分辨率。`AMCL not initialized` 就看 `/amcl_pose` 有没有发布、协方差是不是有限、x 和 y 方差是不是都小于 `0.5`，再排查初始位姿、激光和相关 TF。`TF missing` 先查链路，`TF stale` 则对照全局 TF 的时间戳和仿真时钟。

这个诊断还列出了各生命周期节点的 `inactive/stale`。例如定位刚就绪时，如果 `controller_server` 尚未激活，`/system/ready` 仍可能为 `false`。

### 核心知识点

监控器依次判断物理、定位、总就绪。物理检查覆盖时钟、传感器、控制器和局部 TF。定位在这些检查结果上增加地图、AMCL 初始化及全局 TF。总就绪再检查生命周期状态和查询新鲜度。`system/readiness` 汇总这三层的原因，排障时要对照当前为假的就绪话题。

### 项目中的应用

`readiness_monitor` 使用 `/amcl_pose` 协方差设置初始化标记，`map_cb()` 检查地图尺寸及分辨率。`tick()` 在累计物理原因后继续增加地图、AMCL 和全局 TF 原因，发布定位就绪后才查询已观测的生命周期状态。[地图与 AMCL 检查](../../src/amr_bringup/scripts/readiness_monitor#L88) · [物理输入检查](../../src/amr_bringup/scripts/readiness_monitor#L134) · [定位与总就绪](../../src/amr_bringup/scripts/readiness_monitor#L150) · [诊断发布](../../src/amr_bringup/scripts/readiness_monitor#L176)

### 常见错误

- 确认 AMCL active 后只检查定位话题，跳过物理就绪。
- 只确认能查到 TF，忽略其时间戳。
- 将 `system/readiness` 中的任意 `inactive/stale` 直接归因为定位条件未满足。

[完整原始面试记录](../sessions/2026-12-09.md#q044)
