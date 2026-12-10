# TCP 发送、传输确认与业务接单

## 核心概念

`send()` 返回、对端 TCP ACK、调度任务接单，是三种不同的证据。

## 底层原理

成功返回的字节数表明本地发送调用接受的数据。TCP ACK 对应对端传输层接收。机器人应用还需要解析、校验并回复明确的接单决定。

## 使用场景

调度端在断链或超时时判断业务状态，避免误标为已接单。

## 最小代码示例

局部片段，按注释补齐上下文。本轮未独立运行。

```python
# 假设两端应用定义了此响应格式。
accepted = reply['task_id'] == task_id and reply['status'] == 'accepted'
```

## 当前项目中的实际应用

`MissionNode` 的 goal 回调根据 `admit()` 返回接受或拒绝，执行终态另有 Action result。示例是 TCP 应用协议的假设。 [业务受理分支](../../../src/amr_mission/src/mission_node.cpp#L215) · [执行接口](../../../docs/interfaces.md#L7)

## 常见问题与误区

将成功发送视为对端程序完成接单，或未收到回执就确定对端没有受理。

## 关联知识点

[TCP 字节流与 JSON 分帧](tcp-framing.md) · [Action goal 响应与回调内等待](../ros2/action-response.md) · [会话内任务去重与快照查询](../project/session-dedup.md)

## 来源与验证状态

- 原始问答：[Q042](../../../interview/sessions/2026-12-09.md#q042)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[IETF RFC 9293](https://www.rfc-editor.org/rfc/rfc9293.html#section-3.7) · [Linux man-pages send(2)](https://man7.org/linux/man-pages/man2/send.2.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
