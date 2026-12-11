# AMCL 生命周期与三层就绪

## 核心概念

物理、定位、系统总就绪在项目中依次判断。

## 底层原理

物理检查时钟、传感器、控制器和局部 TF。定位增加有效地图、AMCL 初始化和全局 TF；系统再检查各生命周期状态及查询新鲜度。诊断汇总全部原因。

## 使用场景

当 AMCL active 而 localization_ready 仍为 false 时，沿失败条件取证。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 lifecycle get /amcl
ros2 topic echo /system/physical_ready --once
ros2 topic echo /diagnostics --once
```

## 当前项目中的实际应用

`readiness_monitor` 检查全部协方差元素有限，x、y 方差小于 0.5，并发布 `/system/localization_ready`。`lifecycle_coordinator` 等定位就绪再激活导航控制器及后续节点。 [AMCL 判据](../../../src/amr_bringup/scripts/readiness_monitor#L88) · [就绪分层](../../../src/amr_bringup/scripts/readiness_monitor#L150) · [启动门控](../../../src/amr_bringup/scripts/lifecycle_coordinator#L117)

若物理和定位话题已经为 `true`，总就绪仍为 `false`，从 `system/readiness` 中的 `节点名 inactive/stale` 定位监控对象。固定地图模式依次检查 `map_server`、`amcl`、`controller_server`、`planner_server`、`behavior_server`、`bt_navigator` 和 `collision_monitor`。监控器要求每个节点最近的 `get_state` 响应为 `active`，收到响应的单调时钟时间距当前不超过 2 秒。恢复时诊断级别为 `OK`、消息为 `READY`，三条就绪话题为 `true`。 [生命周期节点列表](../../../src/amr_bringup/scripts/readiness_monitor#L57) · [状态时间记录](../../../src/amr_bringup/scripts/readiness_monitor#L110) · [总就绪和诊断](../../../src/amr_bringup/scripts/readiness_monitor#L167)

## 常见问题与误区

用节点可发现替代生命周期状态，或把所有 inactive/stale 都判为定位失败。

## 关联知识点

[AMCL、SLAM Toolbox 与 map 到 odom](amcl-localization.md) · [TF2 坐标统一与时间可用性](tf-frames-time.md) · [到站停车证据与装卸窗口](../project/docking.md)

## 来源与验证状态

- 原始问答见 [Q039](../../../interview/sessions/2026-12-08.md#q039) · [Q044](../../../interview/sessions/2026-12-09.md#q044) · [Q051](../../raw/interviews/2026-12-11.md#q051)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- Q051 补充条件已核对 4ef45ef 的就绪监控和协调器源码。验证范围为源码与口述，未运行 ROS/Gazebo。
- 通用原理与工具依据：[Nav2 Jazzy AMCL 参数](https://docs.nav2.org/jazzy/configuration_and_development/configuration_guide/others/configuring_amcl/)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-11
