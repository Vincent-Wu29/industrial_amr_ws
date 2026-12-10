# TCP 字节流与 JSON 分帧

## 核心概念

TCP 按顺序提供字节流，应用协议定义 JSON 边界。

## 底层原理

`recv()` 可读到半条、整条或多条消息。换行分帧要求 JSON 单行，每次追加后取出完整帧，保留最后的半条。

## 使用场景

为假设的外部调度连接接收单行 JSON。

## 最小代码示例

初始化已运行此最小示例。

```python
import json

tail = b''
for chunk in (b'{"id":1}\n{"id":', b'2}\n'):
    *frames, tail = (tail + chunk).split(b'\n')
    for frame in frames:
        print(json.loads(frame))
```

## 当前项目中的实际应用

搬运由 `/mission/execute_transport` 接收。`events.jsonl` 采用一行一条 JSON，可类比格式。上面的 TCP 协议是题设。 [实际接口](../../../docs/interfaces.md#L7) · [日志格式](../../../README.md#L162)

## 常见问题与误区

每次 recv 就解析整块数据，或解析第一条后把剩下的前缀清空。

## 关联知识点

[TCP 发送、传输确认与业务接单](tcp-application-ack.md) · [逐行读取 JSONL、筛选与坏行诊断](../engineering/jsonl-diagnostics.md)

## 来源与验证状态

- 原始问答：[Q041](../../../interview/sessions/2026-12-09.md#q041) · [Q048](../../../interview/sessions/2026-12-10.md#q048)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[IETF RFC 9293](https://www.rfc-editor.org/rfc/rfc9293.html#section-3.7) · [Python 3.12 json 文档](https://docs.python.org/3.12/library/json.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
