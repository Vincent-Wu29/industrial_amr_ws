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
