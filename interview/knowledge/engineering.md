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
