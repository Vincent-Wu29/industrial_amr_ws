# 工程实践

## Q010 激光话题的 QoS 可靠性匹配

假设你新写的节点一直收不到 `/scan`，话题名和消息类型都对。检查发现发布端用 `best_effort`，订阅端用 `reliable`。这两个端点能匹配吗？请说明原因。

### 面试参考回答

这两个端点不能匹配。订阅端要求 `reliable`，发布端只提供 `best_effort`，发布端提供的传输可靠性低于订阅端要求。话题名和消息类型都正确时，这项 QoS 不兼容仍会让这对端点之间没有消息。

在这个项目里，我会让订阅激光的节点使用 `rclcpp::SensorDataQoS()`，再确认能收到 LaserScan。这样订阅侧也用 `best_effort`，与桥接配置的传感器数据 QoS 兼容。

### 核心知识点

QoS 匹配用“请求与提供”模型。订阅端声明最低要求，发布端提供能力。可靠性这一项中，`best_effort` 发布配 `reliable` 订阅时不匹配。反过来，`reliable` 发布配 `best_effort` 订阅时，这一项兼容。判断完整匹配时还要检查其他 QoS 策略。  
[ROS 2 Jazzy QoS 官方文档](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst)

### 项目中的应用

- Gazebo bridge 的 [`bridge.yaml`](../../src/amr_simulation/config/bridge.yaml) 为 `/scan` 配置 `SENSOR_DATA`。
- [`motion_guard.cpp`](../../src/amr_mission/src/motion_guard.cpp) 用 `rclcpp::SensorDataQoS()` 订阅 `/scan`。[就绪监控](../../src/amr_bringup/scripts/readiness_monitor) 使用对应的 Python 传感器 QoS。

### 常见错误

- 认为话题名和消息类型相同就能通信。
- 认为订阅设置 `reliable` 可以把发布端提供的 `best_effort` 升级。
- 把传感器数据可靠性与状态话题晚加入时的持久性混在一起。

[完整原始面试记录](../sessions/2026-12-02.md#q010)

## Q013 RViz 固定帧与激光 TF 排障

假设 RViz 的 Fixed Frame 设为 `map` 时看不到 `/scan`，改成 `base_footprint` 后就能看到。结合当前项目，你会优先查什么？请说明理由。

### 面试参考回答

我会先看 RViz 的 LaserScan 状态，排查激光消息能否变换到 `map`。`base_footprint` 下能显示，说明 RViz 已经收到激光，而且从激光帧到车体的变换在那次显示中可用。`map` 下还要经过 `map → odom → base_footprint`，所以我会查这两段。

我会用 `ros2 run tf2_ros tf2_echo map base_footprint` 检查组合变换，再逐段定位。固定地图模式下，缺 `map → odom` 就查 AMCL，缺 `odom → base_footprint` 就查差速控制器。如果两段能查到，再看 RViz 是否报时间外推，检查激光消息的时间戳、`use_sim_time` 和 `/clock`。

### 核心知识点

RViz 显示 LaserScan 时要把数据转换到 Fixed Frame。排障先比较切换坐标系时新增的 TF 段，再检查变换缓冲是否覆盖数据的采集时刻。查到最新变换只证明当前能读到这条链。  
[RViz Jazzy LaserScan 源码](https://raw.githubusercontent.com/ros2/rviz/jazzy/rviz_default_plugins/src/rviz_default_plugins/displays/laser_scan/laser_scan_display.cpp)

### 项目中的应用

- [`amr.urdf.xacro`](../../src/amr_description/urdf/amr.urdf.xacro) 把 `/scan` 配置在 `laser_link`，通过 `base_link` 的固定关节接到 `base_footprint`。
- [`amr.rviz`](../../src/amr_navigation/config/amr.rviz) 用 `map` 作 Fixed Frame，LaserScan 显示订阅 `/scan`。[就绪监控](../../src/amr_bringup/scripts/readiness_monitor) 也分别检查地图、里程计和激光变换。

### 常见错误

- 已经能在机器人局部坐标系显示激光时，忽视 Fixed Frame 变化带来的额外 TF 段。
- 只确认树上有边，漏掉扫描时间的变换可用性。
- 把组合变换缺失直接归因给单一发布节点，没有逐段隔离。

[完整原始面试记录](../sessions/2026-12-03.md#q013)

## Q023 Nav2 到底盘的速度指令链路排障

仿真里，RViz 已经显示一条通往目标点的全局路径，但 AMR 一直停在原地。结合这个项目，你会怎样沿速度指令链路定位问题？

### 面试参考回答

我会先确认 Mission 处于导航阶段，当前 Nav2 目标还在执行。若状态已经到等待装卸或停车清理，静止可能符合任务预期。RViz 的路径只说明规划器曾生成过路径，接下来要确认本次控制有没有产生速度。

在运输模式下，我会在机器人应该移动的同一时间段比较三个话题，用 `ros2 topic echo` 查速度值和时间戳，用 `ros2 topic hz` 看更新频率。先看 `/cmd_vel_plan`。如果这里没有持续的非零速度，查 `controller_server` 的生命周期、`FollowPath` 状态、局部代价地图和 TF。若这里有非零命令，而 `/cmd_vel_nav` 为零或没有更新，就查 `collision_monitor` 的状态、`/scan` 新鲜度以及机器人附近的障碍。

如果 `/cmd_vel_nav` 有非零命令，但 `/diff_drive_controller/cmd_vel` 没收到非零，我会看 `/motion_guard/enabled` 和 Guard 日志，核对运动许可、心跳、仿真时钟、传感器和命令时间戳。若底盘话题有持续的新鲜非零命令，才转向 `ros2_control`、Gazebo 和轮关节反馈，确认控制器已激活，再对照 `/joint_states`、`/odom` 判断车轮和车体是否响应。

### 核心知识点

排查时同时看消息是否存在、`twist.linear.x` 和 `twist.angular.z` 是否非零、`header.stamp` 是否新鲜。看到话题持续发布也可能只是周期性的零速。相邻两个话题的差异只能缩小排查范围，还需要节点状态、日志或传感器数据判断这一层为何停发、过滤或撤权。用 `/joint_states` 和 `/odom` 验证控制指令是否产生物理响应。

### 项目中的应用

运输模式的启动文件将 Nav2 速度重映射至 `/cmd_vel_plan`。`collision_monitor` 处理激光数据后输出 `/cmd_vel_nav`，再由 MotionGuard 检查许可和新鲜度，转发至 `/diff_drive_controller/cmd_vel`。纯导航模式由 Collision Monitor 直接输出给差速控制器。差速控制器使用位置反馈并设置 `0.5 s` 命令超时。[启动接线](../../src/amr_bringup/launch/system.launch.py#L140) · [Collision Monitor 配置](../../src/amr_navigation/config/nav2.yaml#L31) · [MotionGuard](../../src/amr_mission/src/motion_guard.cpp#L24) · [底盘配置](../../src/amr_simulation/config/controllers.yaml#L19)

### 常见错误

- 看到 RViz 的路径就认为当前控制器已经输出非零速度。
- 只观察消息频率，遗漏速度值、消息时间戳或任务已经进入停车阶段。
- 看到 `/cmd_vel_nav` 有非零命令就断言车轮已经接到并执行。

[完整原始面试记录](../sessions/2026-12-04.md#q023)

## Q030 运动门控零速的状态与日志排查

在运输模式下，`/cmd_vel_plan` 和 `/cmd_vel_nav` 都在持续发布非零速度，但 `/diff_drive_controller/cmd_vel` 持续为零。你会优先检查哪个节点，用什么证据判断速度为什么没有转发？

### 面试参考回答

我会先查 `motion_guard`，因为它订阅 `/cmd_vel_nav`，并把符合条件的速度转发到底盘。先对照 `/mission/state` 和 `/motion_guard/enabled`。如果处于到站停车、等待装卸或取消清理，许可关闭并发零速度符合预期。

如果任务仍在导航，我会查门控是否曾打开、何时关闭，再对齐那一时刻的日志。比如看到 `COMMAND_STAMP`，就把速度命令的 `header.stamp` 和仿真时间对照。看到 `HEARTBEAT_SENSOR_OR_CLOCK`，就查 `/mission/heartbeat`、`/clock`、`/scan` 和 `/odom`。如果报 `VELOCITY_LIMIT`，就核对前向和角速度是否超限，以及是否有其他不受支持的速度分量。用任务阶段、许可变化和日志说明为何没转发。

### 核心知识点

`/cmd_vel_nav` 是门控输入，`/diff_drive_controller/cmd_vel` 是底盘命令。转发非零速度需有显式许可且校验通过。许可关闭时 Guard 周期性输出零速度，正常主动关闭与异常撤权都可能显示 `false`。需要用任务状态和日志区分。Guard 同时检查传感器的接收间隔与消息时间戳，持续发布也可能伴随时间戳过期。

### 项目中的应用

`MotionGuard` 发布 `/motion_guard/enabled`。收速回调检查许可、命令时间戳和速度，墙钟定时器检查仿真推进等健康条件。`MissionCore` 在导航结束或任务终止时发出 `DisableGuard`。测试覆盖非零时间戳保留、过期命令撤权和等待时的传感器失效。[门控实现](../../src/amr_mission/src/motion_guard.cpp#L24) · [撤权日志](../../src/amr_mission/src/motion_guard.cpp#L167) · [到站撤权](../../src/amr_mission/src/mission_core.cpp#L203) · [门控测试](../../src/amr_mission/test/test_motion_guard.py#L18)

### 常见错误

- 看到许可 `false` 就断定是异常撤权，遗漏业务主动关闭或未获许可。
- 用消息频率替代时间戳年龄或速度合法性检查。
- 跳过门控状态，直接把零速归因给 Nav2 或差速控制器。

[完整原始面试记录](../sessions/2026-12-07.md#q030)
