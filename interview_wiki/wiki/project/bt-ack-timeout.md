# Nav2 BT 子动作确认超时

## 核心概念

BT 等子动作或服务确认的预算、整段导航的预算、取消清理预算分别设置。

## 底层原理

ACK 超时可发生在顶层导航目标已被受理但子动作尚未确认时。需要用日志和同一注入条件的参数对照解释。

## 使用场景

复盘顶层 goal 已接受、机器人未动的 Nav2 联调。

## 最小代码示例

ROS 命令需在已加载相应工作空间的 Jazzy Bash 环境使用。本轮未运行。

```bash
ros2 param get /bt_navigator default_server_timeout
```

## 当前项目中的实际应用

当前 `nav2.yaml` 配置 1000 ms。仓库测试注入约 120 ms 确认延迟，对照 20 ms 与当前配置。Q026 用户自述约 150 ms 为另一条个人实验口径。 [确认预算](../../../src/amr_navigation/config/nav2.yaml#L78) · [自动夹具延迟](../../../src/amr_navigation/test/test_bt_acknowledgement.py#L48) · [对照参数](../../../src/amr_navigation/test/test_bt_acknowledgement.py#L77)

## 常见问题与误区

用源码中的 120 ms 替换自述的 150 ms，或把调整短确认预算理解成放宽所有任务超时。

## 关联知识点

[个人联调案例与验证证据](../engineering/case-evidence.md) · [Action goal 响应与回调内等待](../ros2/action-response.md) · [Nav2 速度链路和运动门控](../navigation/motion-guard.md)

## 来源与验证状态

- 原始问答：[Q026](../../../interview/sessions/2026-12-07.md#q026)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
