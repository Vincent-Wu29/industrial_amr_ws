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
