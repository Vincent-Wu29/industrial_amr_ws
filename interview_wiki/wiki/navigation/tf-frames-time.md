# TF2 坐标统一与时间可用性

## 核心概念

比较坐标要先将它们表达在同一坐标系。TF2 变换带时间。

## 底层原理

目标帧与源帧的选取决定变换方向。链路连通只证明存在可查关系，还需看数据时间点在可用范围内。RViz 的 Fixed Frame 改变了传感器数据所需的 TF 链。

## 使用场景

工位到站判定、激光显示和时间戳诊断。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 run tf2_ros tf2_echo map odom
ros2 run tf2_ros tf2_echo odom base_footprint
```

## 当前项目中的实际应用

到站检查调用 `lookupTransform("map", "base_footprint", ...)`，与地图站点比较。就绪监控观察全局和局部 TF 时间戳。 [到站 TF](../../../src/amr_mission/src/mission_node.cpp#L324) · [局部及全局 TF](../../../src/amr_bringup/scripts/readiness_monitor#L143)

## 常见问题与误区

直接比较 odom 位姿与 map 工位，或跨时钟比较时间戳。

## 关联知识点

[AMCL、SLAM Toolbox 与 map 到 odom](amcl-localization.md) · [到站停车证据与装卸窗口](../project/docking.md) · [AMCL 生命周期与三层就绪](readiness.md)

## 来源与验证状态

- 原始问答：[Q011](../../../interview/sessions/2026-12-02.md#q011) · [Q013](../../../interview/sessions/2026-12-03.md#q013)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS REP-105](https://raw.githubusercontent.com/ros-infrastructure/rep/master/rep-0105.rst) · [RViz Jazzy LaserScan 显示源码](https://raw.githubusercontent.com/ros2/rviz/jazzy/rviz_default_plugins/src/rviz_default_plugins/displays/laser_scan/laser_scan_display.cpp)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
