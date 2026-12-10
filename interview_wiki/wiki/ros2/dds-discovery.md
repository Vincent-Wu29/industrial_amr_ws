# DDS 域和 ROS 2 CLI daemon

## 核心概念

DDS 域划分发现范围。ROS CLI daemon 为图查询保存图信息。

## 底层原理

ROS_DOMAIN_ID 不同导致节点相互隔离。已有 daemon 保留自己的启动环境，直接查询可对照当前环境的发现结果。

## 使用场景

同一主机两终端看到不同节点或话题时，先对齐域、RMW，再区分直接发现与 daemon。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
printenv ROS_DOMAIN_ID
printenv RMW_IMPLEMENTATION
ros2 topic list --no-daemon --spin-time 2
```

## 当前项目中的实际应用

`scenario_runner` 为仿真子进程注入 DDS 域并记录到产物。项目运行指南推荐 Cyclone DDS。 [域注入](../../../src/amr_bringup/scripts/scenario_runner#L618) · [新终端环境](../../../README.md#L48)

## 常见问题与误区

只查看已 source 的工作空间，遗漏实际仿真进程和 daemon 使用的环境。

## 关联知识点

[ROS 2 工作空间加载与安装前缀](../linux_network/workspace-overlay.md) · [QoS 可靠性请求与提供](qos-reliability.md)

## 来源与验证状态

- 原始问答：[Q046](../../../interview/sessions/2026-12-10.md#q046)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Jazzy DDS 域说明](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Domain-ID.rst) · [ROS 2 Jazzy 动态发现配置](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Tutorials/Advanced/Improved-Dynamic-Discovery.rst) · [ROS 2 Jazzy RMW 排障指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/How-To-Guides/Working-with-multiple-RMW-implementations.rst) · [ROS 2 Jazzy CLI DirectNode 源码](https://github.com/ros2/ros2cli/blob/jazzy/ros2cli/ros2cli/node/direct.py#L88)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
