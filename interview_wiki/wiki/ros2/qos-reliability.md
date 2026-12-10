# QoS 可靠性请求与提供

## 核心概念

发布端提供可靠性，订阅端请求可靠性。涉及其他策略时也需要满足相应兼容规则。

## 底层原理

可靠发布可匹配尽力订阅；尽力发布不能满足可靠订阅。可靠性按端点配对判断。

## 使用场景

激光或状态话题存在但订阅未匹配时排查。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic info /scan -v
```

## 当前项目中的实际应用

`readiness_monitor` 为 `/scan` 选择 `qos_profile_sensor_data`，现场可查看实际发布端配置。 [传感器订阅](../../../src/amr_bringup/scripts/readiness_monitor#L43)

## 常见问题与误区

要求两端可靠性字符串总是相同，或认为可靠发布让尽力订阅也获得可靠交付。

## 关联知识点

[QoS 持久性与晚加入读者](qos-durability.md) · [DDS 域和 ROS 2 CLI daemon](dds-discovery.md)

## 来源与验证状态

- 原始问答：[Q010](../../../interview/sessions/2026-12-02.md#q010) · [Q032](../../../interview/sessions/2026-12-08.md#q032)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Jazzy QoS 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
