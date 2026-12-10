# ROS 2

## Q003 在回调中等待 Action goal 响应

在当前项目中，如果 `MissionNode::send_nav()` 调用 `async_send_goal()` 后，立刻在同一个回调里用 `future.get()` 等待 Nav2 的 goal 响应，会发生什么？请说明原因。

### 面试参考回答

会卡住。这个 future 等的是 Nav2 接受或拒绝 goal。即使 Nav2 已经发回响应，客户端也需要 Executor 处理这个响应，才能让 future 就绪。当前 `MissionNode` 用的是单线程 Executor，唯一的线程已经在 `get()` 里等待，所以处理响应的代码一直没有机会执行。

项目里是发送 goal 后就让当前回调返回。后续由 `goal_response_callback` 把接受或拒绝交给状态机，由 `result_callback` 处理导航终态。这也让定时器、心跳和取消能继续处理。

### 核心知识点

判断异步请求能否在回调里等待，要看谁能把 future 设为就绪。ROS 2 Jazzy 的 Action Client 处理 goal 响应时，会先兑现 promise，再调用用户注册的 goal 响应回调。接受时 future 提供 goal handle，拒绝时得到空指针。项目使用 `rclcpp::spin()`，唯一的回调执行线程被 `get()` 占住时，客户端无法处理响应。[Jazzy Action Client 源码](https://raw.githubusercontent.com/ros2/rclcpp/jazzy/rclcpp_action/include/rclcpp_action/client.hpp) · [Jazzy Executor 源码](https://raw.githubusercontent.com/ros2/rclcpp/jazzy/rclcpp/src/rclcpp/executors.cpp)

项目的 200 ms 定时器既推进状态机，也发送心跳。定时器一同阻塞时，状态机自己的超时逻辑也无法被执行。

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 的 `send_nav()` 注册 goal 响应、反馈和结果回调，调用 `async_send_goal()` 后返回。构造函数建立状态机与心跳定时器，`main()` 调用 `rclcpp::spin()`。
- [`motion_guard.cpp`](../../src/amr_mission/src/motion_guard.cpp) 独立检查 Mission 心跳。默认心跳超时为 0.6 秒，失去新鲜心跳时会撤销已开启的运动许可。

### 常见错误

- 把 goal 接受响应说成导航完成。
- 以为服务端一发响应，未来值就会就绪，漏掉客户端侧由 Executor 调度的响应处理。
- 只说回调会慢下来，漏掉当前回调等待同一个执行线程所造成的死锁。

[完整原始面试记录](../sessions/2026-12-01.md#q003)

## Q004 导航 Action 与装卸确认 Service

结合当前项目，为什么 `/navigate_to_pose` 用 Action，而 `/mission/confirm_operation` 用 Service？

### 面试参考回答

`/navigate_to_pose` 用 Action，因为它代表一段需要持续执行的导航。Mission 发出目标后，先知道 Nav2 是否接受，执行中可以收到剩余距离等反馈，必要时可以请求取消，最后再拿到导航的终态。

`/mission/confirm_operation` 用 Service，因为它是一次工位结果上报。装货或卸货有了结果后，人工或模拟站点把任务、站点、当前交互和操作结果一起提交。Mission 校验后回复是否接受这条确认，失败时会带上原因。同一次调用就能完成上报和应答。

### 核心知识点

用接口要表达的交互来判断选型。导航需要 goal、执行反馈、取消请求和最终结果。装卸确认需要提交一条已经产生的操作结果，并得到处理回执。

`ConfirmOperation` 的 `accepted` 表示确认请求获接受，`outcome` 表示装卸操作结果。例如，设备上报 `FAILURE`，只要匹配当前交互，Service 仍可以返回 `accepted=true`，状态机会处理设备失败。

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 的 Nav2 Action Client 分别登记 goal 响应、反馈和结果回调。取消时调用 `async_cancel_goal()`。
- [`ConfirmOperation.srv`](../../src/amr_interfaces/srv/ConfirmOperation.srv) 定义工位操作、交互 ID、操作结果和处理回执。[ `MissionCore::confirm()`](../../src/amr_mission/src/mission_core.cpp) 校验并应用确认。

### 常见错误

- 只按处理时间长短选接口，忽略反馈、取消和终态需求。
- 把确认请求获接受与工位操作成功混在一起。
- 认为任务节点收到确认请求后才开始实际装卸操作。

[完整原始面试记录](../sessions/2026-12-01.md#q004)

## Q008 状态订阅与按任务查询

如果你要做一个界面，实时显示当前搬运进度，你会选择订阅 `/mission/state`，还是反复调用 `/mission/get_transport`？请说明理由。

### 面试参考回答

我会订阅 `/mission/state`。MissionNode 的 200 毫秒墙钟定时器会发布当前状态，状态机产生事件时也会发布状态，所以界面能随消息推送更新。

`/mission/get_transport` 适合按任务 ID 查询，比如重连后查某一单最终是完成还是失败。每次查询都会让 MissionNode 执行一次服务回调。查询太频繁时，会跟定时器等回调竞争单线程 Executor 的执行时间。

### 核心知识点

按调用方的需求选接口。界面持续看当前状态时，服务端可以把同一份 Topic 消息发布给多个订阅者。按任务 ID 查一次结果时，Service 的请求和响应可以带上查询条件和查找结果。

单线程 Executor 按顺序处理就绪回调。服务回调会正常返回，轮询引入的是额外请求与执行开销。这与 Q003 中在回调内持续等待同一线程处理响应的死锁机制不同。

### 项目中的应用

- [`MissionNode::publish_state()`](../../src/amr_mission/src/mission_node.cpp) 由 200 ms 墙钟定时器调用，`drain()` 也会在处理状态事件时发布快照。
- [`GetTransport.srv`](../../src/amr_interfaces/srv/GetTransport.srv) 按 `task_id` 请求，返回 `found` 和 `snapshot`。[`MissionCore::find()`](../../src/amr_mission/src/mission_core.cpp) 查找活动任务或本会话历史。

### 常见错误

- 遇到持续状态更新时，只考虑定时轮询服务。
- 把服务回调的处理时间和调度等待等同于死锁。
- 只看当前状态，遗漏任务结束后按 ID 查询会话内终态的需求。

[完整原始面试记录](../sessions/2026-12-02.md#q008)

## Q009 状态话题与晚加入订阅

状态面板启动时，搬运任务已经执行了一段时间。结合 `/mission/state` 的 QoS，面板能在下一次发布前拿到一条已有的状态吗？请说明需要满足的条件。

### 面试参考回答

可以拿到发布者缓存的状态。`/mission/state` 的发布者配置了 `transient_local`，使用 Keep Last、深度 1，所以它最多保留一条最近发布的快照。面板的订阅也要开启 `transient_local`，并确保其他 QoS 兼容。项目里可以直接按发布端使用 `reliable`、`transient_local` 和深度 1。发布者仍在线且确实有缓存时，双方匹配后就能收到已有的一条快照，即使发布者还没再发。

订阅端如果使用 `volatile`，仍可以收匹配之后新发布的状态。旧消息还能不能赶在下一次周期发布前收到，也取决于发现和匹配耗时。

### 核心知识点

把 QoS 的三个概念分开。持久性决定消息是否可以提供给晚加入的订阅者，历史策略和深度决定缓存多少条，可靠性决定传输可靠性。状态话题可以把最新一条快照提供给晚加入者。  
[ROS 2 Jazzy QoS 官方文档](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst)

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 对 `/mission/state` 使用 `rclcpp::QoS(1).reliable().transient_local()`。
- [`simulated_station`](../../src/amr_mission/scripts/simulated_station) 的状态订阅也使用 `TRANSIENT_LOCAL` 和深度 1。

### 常见错误

- 把 `reliable` 理解成历史消息缓存。
- 只给发布端配 `transient_local`，订阅端仍用 `volatile`，却期待补发旧消息。
- 把缓存深度 1 理解成保存任务的全部历史。

[完整原始面试记录](../sessions/2026-12-02.md#q009)

## Q032 reliable 发布与 best_effort 订阅的匹配

假设 `/scan` 发布端使用 `reliable`，一个调试节点用 `best_effort` 订阅，其他 QoS 策略均兼容。这两个端点能匹配吗？请说明原因。

### 面试参考回答

可以。ROS 2 QoS 兼容性按请求与提供模型判断。订阅端用 `best_effort`，接受尽力而为的传输；发布端提供 `reliable`，满足了这项要求。题目已假设其余 QoS 兼容，所以这两个端点可以匹配。反过来，如果订阅端要求 `reliable`，发布端只提供 `best_effort`，可靠性这一项会造成不匹配。

### 核心知识点

可靠性匹配有方向。发布端提供的可靠性要达到订阅端请求的等级，同一个话题上不同端点分别匹配。`best_effort` 订阅仍按尽力而为的可靠性语义工作。排查实际系统可以用 `ros2 topic info /scan -v` 查看端点 QoS，再逐项判断兼容性。[ROS 2 Jazzy QoS 官方文档](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst)

### 项目中的应用

题目为假设配置。项目实际的 Gazebo 桥接对 `/scan` 采用 `SENSOR_DATA`，MotionGuard 使用 `rclcpp::SensorDataQoS()`，就绪监控使用 `qos_profile_sensor_data` 订阅。[激光桥接](../../src/amr_simulation/config/bridge.yaml#L6) · [MotionGuard](../../src/amr_mission/src/motion_guard.cpp#L30) · [就绪监控](../../src/amr_bringup/scripts/readiness_monitor#L43)

### 常见错误

- 把可靠性匹配当成两侧必须设置相同值。
- 把提供和请求的判断方向调换。
- 认为可靠性匹配就可以跳过对其他 QoS 的检查。

[完整原始面试记录](../sessions/2026-12-08.md#q032)

## Q033 volatile 订阅与晚加入的历史样本

一个监控节点用 `volatile` 订阅 `/mission/state`。发布端用 `transient_local`，在它加入前已经缓存了一条状态，其他 QoS 策略均兼容。订阅匹配后，这个节点能收到那条加入前的状态吗？请说明原因。

### 面试参考回答

不能收到之前那条。`transient_local` 发布端会保留已有状态，`volatile` 订阅端只接收匹配后新发布的状态。两端可以正常匹配，监控节点会从之后发布的数据开始接收。

如果面板启动时就想读到已有状态，可以把订阅端也设为 `transient_local`，并保持其余 QoS 兼容。发布者仍在线且缓存中有一条状态时，就可以在匹配后获得这条快照。

### 核心知识点

端点的 QoS 兼容性决定是否能通信，参与匹配前已发送的样本是否会交付由双方的持久性设置决定。缓存深度限制可保留的样本数量。这个项目的 `/mission/state` 发布端深度为 1，可向正确配置的晚加入订阅者提供最近一条快照。[ROS 2 Jazzy QoS 官方文档](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst)

### 项目中的应用

`MissionNode` 以 `rclcpp::QoS(1).reliable().transient_local()` 发布 `/mission/state`。工位模拟节点的状态订阅也使用 `TRANSIENT_LOCAL` 和深度 1。周期更新或状态事件都会产生新样本。[状态发布者](../../src/amr_mission/src/mission_node.cpp#L129) · [工位状态订阅者](../../src/amr_mission/scripts/simulated_station#L24) · [接口说明](../../docs/interfaces.md#L12)

### 常见错误

- 把未收到历史样本理解成端点完全不兼容。
- 只配置发布端持久性就期待每个新订阅者都收到缓存。
- 把深度 1 当成保留所有任务历史。

[完整原始面试记录](../sessions/2026-12-08.md#q033)

## Q034 多线程 Executor 与默认互斥回调组

假设把 `MissionNode` 改用 `MultiThreadedExecutor`，`/mission/get_transport` 服务和任务定时器仍使用节点的默认 Callback Group。这两个回调能同时执行吗？请说明原因。

### 面试参考回答

不能同时执行。`MultiThreadedExecutor` 有多条工作线程，可是题设里的查询服务和任务定时器都在同一个默认 Callback Group。默认组是 `MutuallyExclusive`。如果正在执行 `get_transport`，即使另有空闲线程，也要等这个回调结束，才能执行同组里的定时器。反过来也一样。

如果确实要让它们并行，可以让两个回调进入不同的互斥组，用多线程执行器调度。但项目的查询读 `MissionCore` 快照，定时器会更新它。允许两者同时运行时，就需要对同一份共享状态使用一致的同步策略。

### 核心知识点

Executor 提供执行线程并选择可运行的回调，Callback Group 约束回调能否重叠。一个 `MutuallyExclusive` 组同一时刻最多执行一个回调。不同组在有可用线程且回调就绪时可以并行。`Reentrant` 组允许同组不同回调乃至同一回调的多个调用重叠，代码需满足并发访问条件。[ROS 2 Jazzy 官方指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Using-callback-groups.rst) · [rclcpp 默认组源码](https://github.com/ros2/rclcpp/blob/jazzy/rclcpp/src/rclcpp/node_interfaces/node_base.cpp#L134)

### 项目中的应用

当前 `MissionNode` 通过 `rclcpp::spin()` 串行处理这两个回调。查询服务调用 `core_->find()`，定时器周期调用 `core_->tick()`，创建时均使用默认回调组。题设只改变执行器。[查询服务](../../src/amr_mission/src/mission_node.cpp#L163) · [任务定时器](../../src/amr_mission/src/mission_node.cpp#L243) · [节点入口](../../src/amr_mission/src/mission_node.cpp#L662)

### 常见错误

- 认为执行器有多条线程，所有就绪回调都能同时执行。
- 认为互斥组的限制会跨所有回调组。
- 将回调改到不同组之后，忽略原本靠串行访问的共享数据。

[完整原始面试记录](../sessions/2026-12-08.md#q034)

## Q045 默认互斥回调组与工作线程调度

假设 `MissionNode` 改用有两个工作线程的 `MultiThreadedExecutor`，任务定时器和 `/mission/get_transport` 服务都沿用节点的默认回调组。定时器回调还在运行时，查询服务的回调能在另一个线程立即执行吗？请说明原因。

### 面试参考回答

查询回调要等。节点默认的 Callback Group 是 `MutuallyExclusive`，同一个组在任意时刻最多运行一个回调。即使第二个工作线程空闲，只要定时器还占用这个组，它就不能开始执行查询。定时器结束后，查询可以由执行器分配给任一可用线程。

如果希望允许同时执行，可以把定时器和服务放进两个独立的互斥组。在两个回调都就绪而且有可用线程时，它们可以并行。此时查询会读 `MissionCore` 的状态，定时器可能同时修改同一份状态，需要为这些访问设计一致的同步方式。

### 核心知识点

Callback Group 定义回调的并发约束，Executor 负责调度线程。`MutuallyExclusive` 组限制组内回调的执行重叠区间，先后执行的回调可以落到不同工作线程。不同组可以分别由工作线程执行。判断并发时分别核对执行器类型、所属组、回调就绪和工作线程可用性。[ROS 2 Jazzy 回调组指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Using-callback-groups.rst)

### 项目中的应用

现有代码通过 `rclcpp::spin()` 在单线程执行器上运行。查询服务读取 `core_->find()`，周期定时器更新任务核心，两处创建时都使用默认组。题设只假设把执行器替换成多线程版本。[查询回调](../../src/amr_mission/src/mission_node.cpp#L163) · [任务定时器](../../src/amr_mission/src/mission_node.cpp#L243) · [运行入口](../../src/amr_mission/src/mission_node.cpp#L662)

### 常见错误

- 把互斥组理解为线程绑定。
- 把不同组允许并行理解为每次必然同时执行。
- 允许并行后沿用依赖串行访问的共享状态。

[完整原始面试记录](../sessions/2026-12-09.md#q045)

## Q046 同机终端的 DDS 发现与 ROS 2 CLI daemon 排障

在同一台 Ubuntu 主机上，终端 A 启动了 AMR 仿真，执行 `ros2 topic list` 能看到 `/mission/state`。终端 B 已加载同一个工作空间，执行相同命令却看不到这个话题。你会怎样排查两个终端之间的 ROS 2 节点发现问题？

### 面试参考回答

我先查仿真进程启动时实际使用的 `ROS_DOMAIN_ID`，再和终端 B 对比。域 ID 不同，即使在同一台主机也无法互相发现。这个项目的批量仿真可能给子进程单独设置域 ID，所以我会看启动参数或本次产物中的 `ros_domain_id`。接着对齐项目使用的 `RMW_IMPLEMENTATION`，通常是 `rmw_cyclonedds_cpp`。

我会在 B 上执行 `ros2 topic list --no-daemon --spin-time 2`。这会用 B 的当前环境直接发现话题，并留两秒给发现过程。如果直接能看到，普通查询仍看不到，就优先检查对应域的 daemon 是否继承了旧环境，再用对齐后的环境重启 daemon 复查。如果两边直接查询的结果仍有差异，就继续查 `ROS_AUTOMATIC_DISCOVERY_RANGE` 等发现配置。

### 核心知识点

DDS 域提供逻辑隔离，发现前应核对仿真进程的运行环境。RMW 对齐可减少排查变量。ROS 2 CLI daemon 缓存 ROS 图信息，并保留进程启动时的配置。普通查询与绕过 daemon 的对照有助于定位故障。Jazzy 的 `--spin-time` 可为直接查询留出发现时间。[DDS 域说明](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Domain-ID.rst) · [RMW 与 daemon 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Working-with-multiple-RMW-implementations.rst) · [Jazzy 发现设置](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Tutorials/Advanced/Improved-Dynamic-Discovery.rst) · [CLI 参数源码](https://github.com/ros2/ros2cli/blob/jazzy/ros2cli/ros2cli/node/direct.py#L88)

### 项目中的应用

项目 README 建议新终端显式设置 Cyclone DDS。`scenario_runner` 为仿真子进程设置域 ID，并把实际域写入产物元数据。源码及官方 CLI 参数已核对，本轮未执行 ROS 2 仿真。[新终端配置](../../README.md#L48) · [域 ID 注入](../../src/amr_bringup/scripts/scenario_runner#L618) · [域 ID 元数据](../../src/amr_bringup/scripts/scenario_runner#L144)

### 常见错误

- 只对比是否加载工作空间，漏查运行进程的域 ID。
- 修改当前终端的环境后，认为已有 daemon 自动跟着切换。
- 发现列表看不到话题时，跳过域和图发现，直接调整订阅 QoS。

[完整原始面试记录](../sessions/2026-12-10.md#q046)
