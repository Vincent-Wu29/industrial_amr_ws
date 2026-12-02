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
