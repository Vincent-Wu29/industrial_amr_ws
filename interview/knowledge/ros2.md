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
