# QoS 持久性与晚加入读者

## 核心概念

Transient local 发布端为晚加入的相应读者保存样本。

## 底层原理

持久性兼容与历史交付需要分别判断。对此处的历史样本，发布和订阅两端应配置 transient local，保留上限还受 QoS history/depth 限制。

## 使用场景

显示最近的任务快照，排查晚启动的监控节点。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 topic echo /mission/state --qos-durability transient_local --once
```

## 当前项目中的实际应用

`MissionNode` 为 `/mission/state` 设置 reliable、transient_local、depth 1，并持续发布状态。 [状态 QoS](../../../src/amr_mission/src/mission_node.cpp#L129) · [状态频率与 QoS](../../../docs/interfaces.md#L12)

## 常见问题与误区

看到 volatile 读者后来收到更新，就断定补收了订阅前的样本。

## 关联知识点

[QoS 可靠性请求与提供](qos-reliability.md) · [状态订阅、定向查询与装卸确认接口](mission-interfaces.md)

## 来源与验证状态

- 原始问答：[Q009](../../../interview/sessions/2026-12-02.md#q009) · [Q033](../../../interview/sessions/2026-12-08.md#q033)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ROS 2 Jazzy QoS 指南](https://raw.githubusercontent.com/ros2/ros2_documentation/jazzy/source/Concepts/Intermediate/About-Quality-of-Service-Settings.rst)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
