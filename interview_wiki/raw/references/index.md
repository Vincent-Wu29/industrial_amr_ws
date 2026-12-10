# 参考资料登记

技术来源与本地依据按链接保留。该目录后续只追加新来源或勘误，页面中的运行状态以具体记录为准。

## LLM

- [Karpathy · LLM Wiki](https://gist.github.com/karpathy/442a6bf555914893e9891c11519de94f)。三层结构与摄入、查询、检查工作流。

## 通用技术资料

| 来源 | 支持的结论 |
|---|---|
| [WG21 N4659 · C++17 工作草案](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2017/n4659.pdf) | [dcl.ref]、[intro.races]、[unique.ptr]。 |
| [ROS 2 Action 设计](https://design.ros2.org/articles/actions.html) | Goal、反馈、取消和结果。 |
| [rclcpp_action Jazzy Client 源码](https://raw.githubusercontent.com/ros2/rclcpp/jazzy/rclcpp_action/include/rclcpp_action/client.hpp) | goal 响应产生 handle、兑现 future 的实现。 |
| [ROS 2 Jazzy Callback Group 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Using-callback-groups.rst) | 默认互斥组与多线程并行约束。 |
| [ROS 2 Jazzy QoS 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst) | 请求与提供兼容表、可靠性和持久性。 |
| [ROS 2 Jazzy DDS 域说明](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Domain-ID.rst) | ROS_DOMAIN_ID 和发现隔离。 |
| [ROS 2 Jazzy 动态发现配置](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Tutorials/Advanced/Improved-Dynamic-Discovery.rst) | 发现范围与静态 peers。 |
| [ROS 2 Jazzy RMW 排障指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Working-with-multiple-RMW-implementations.rst) | RMW 环境和已有 daemon 的影响。 |
| [ROS 2 Jazzy CLI DirectNode 源码](https://github.com/ros2/ros2cli/blob/jazzy/ros2cli/ros2cli/node/direct.py#L88) | 直接查询等待参数。 |
| [ROS REP-105](https://raw.githubusercontent.com/ros-infrastructure/rep/master/rep-0105.rst) | map、odom、机器人机体坐标系的职责。 |
| [RViz Jazzy LaserScan 显示源码](https://raw.githubusercontent.com/ros2/rviz/jazzy/rviz_default_plugins/src/rviz_default_plugins/displays/laser_scan/laser_scan_display.cpp) | 传感器显示与 TF 时间条件。 |
| [Nav2 Jazzy AMCL 参数](https://docs.nav2.org/jazzy/configuration_and_development/configuration_guide/others/configuring_amcl/) | 固定地图定位和 tf_broadcast。 |
| [ros2_control Jazzy 差速控制器](https://control.ros.org/jazzy/doc/ros2_controllers/diff_drive_controller/doc/userdoc.html) | 底盘 twist、轮速反馈和 odom TF。 |
| [colcon 环境脚本](https://colcon.readthedocs.io/en/released/developer/environment.html) | Shell 激活及安装前缀。 |
| [procps-ng top(1) 手册](https://man7.org/linux/man-pages/man1/top.1.html) | 进程显示、CPU 排序及命令行切换。 |
| [IETF RFC 9293](https://www.rfc-editor.org/rfc/rfc9293.html#section-3.7) | TCP 分段与应用写入边界。 |
| [Linux man-pages send(2)](https://man7.org/linux/man-pages/man2/send.2.html) | 发送调用成功与交付的语义。 |
| [Python 3.12 json 文档](https://docs.python.org/3.12/library/json.html) | loads、JSONDecodeError。 |
| [Python 3.12 enumerate 文档](https://docs.python.org/3.12/library/functions.html#enumerate) | 遍历序号和元素。 |

## 项目与履历资料

- [项目 README](../../../README.md) · [源码导读](../../../docs/architecture.md) · [接口表](../../../docs/interfaces.md) · [运行环境](../../../docs/environment.md)。
- [ROS2 机器人软件开发简历](../../../output/resume/ROS2机器人软件开发简历.md)。本地 Markdown 与工作区父目录简历文本的 SHA-256 一致，工作职责与量化成果仍有占位，需本人补充。
- [面试准备计划](../../../output/resume/ROS2机器人软件社招面试准备计划.md) 与 [综合题集](../../../output/resume/机器人软件社招面试题集.md) 提供历史选题依据。
- [历史知识笔记](../../../interview/README.md#知识分类) 保留既有口述参考与原核查链接。
