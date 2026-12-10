# AMCL、SLAM Toolbox 与 map 到 odom

## 核心概念

已知地图下用 AMCL 估计位置，建图模式用 SLAM Toolbox 建立地图。

## 底层原理

AMCL 用里程计进行运动预测并用激光与已知地图观测更新粒子。由全局定位与局部里程计关系估计 `map → odom`。本项目控制器负责 `odom → base_footprint`。

## 使用场景

解释固定地图定位与建图启动模式，追踪 TF 发布者。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic echo /amcl_pose --once
ros2 run tf2_ros tf2_echo map odom
```

## 当前项目中的实际应用

`nav2.yaml` 明确 AMCL 的 map、odom、base_footprint 和 TF 广播。映射模式启动 `slam_toolbox`。 [AMCL 参数](../../../src/amr_navigation/config/nav2.yaml#L6) · [建图分支](../../../src/amr_bringup/launch/system.launch.py#L142)

## 常见问题与误区

把 AMCL 的修正归给 `odom → base_footprint`，或把 AMCL 当作建图器。

## 关联知识点

[TF2 坐标统一与时间可用性](tf-frames-time.md) · [AMCL 生命周期与三层就绪](readiness.md)

## 来源与验证状态

- 原始问答：[Q012](../../../interview/sessions/2026-12-02.md#q012) · [Q024](../../../interview/sessions/2026-12-04.md#q024) · [Q031](../../../interview/sessions/2026-12-08.md#q031)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[Nav2 Jazzy AMCL 参数](https://docs.nav2.org/jazzy/configuration_and_development/configuration_guide/others/configuring_amcl/) · [ROS REP-105](https://raw.githubusercontent.com/ros-infrastructure/rep/master/rep-0105.rst)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
