# 逐行读取 JSONL、筛选与坏行诊断

## 核心概念

使用逐行读取来限制内存占用，逐行捕获 JSON 解析错误并维持输出契约。

## 底层原理

`enumerate(events, start=1)` 产生 `(行号, 行文本)`。`json.loads` 返回 Python 对象，JSON 对象对应字典。结果与诊断分别写到 stdout、stderr。

## 使用场景

从大型 `events.jsonl` 查任务事件，同时保留坏行证据。

## 最小代码示例

初始化已运行此最小示例。

```python
import json
import sys

with open('events.jsonl', encoding='utf-8') as events:
    for number, line in enumerate(events, start=1):
        try:
            event = json.loads(line)
        except json.JSONDecodeError as error:
            print(f'{number}: {error}', file=sys.stderr)
            continue
        if isinstance(event, dict) and event.get('task_id') == 'TASK-001':
            if 'event_type' in event:
                print(event['event_type'])
```

## 当前项目中的实际应用

`MissionNode::record()` 输出 `task_id`、`event_type`、`error_code` 等 JSONL 字段。示例为练习片段，不是仓库脚本。 [事件字段](../../../src/amr_mission/src/mission_node.cpp#L371) · [日志路径](../../../README.md#L162)

## 常见问题与误区

将行号传给 json.loads，或输出整个对象和混入 stdout 的错误信息。

## 关联知识点

[TCP 字节流与 JSON 分帧](../linux_network/tcp-framing.md) · [第二单被拒的集成验证](integration-admission-test.md)

## 来源与验证状态

- 原始问答：[Q016](../../../interview/sessions/2026-12-03.md#q016) · [Q017](../../../interview/sessions/2026-12-03.md#q017) · [Q036](../../../interview/sessions/2026-12-08.md#q036) · [Q037](../../../interview/sessions/2026-12-08.md#q037)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[Python 3.12 json 文档](https://docs.python.org/3.12/library/json.html) · [Python 3.12 enumerate 文档](https://docs.python.org/3.12/library/functions.html#enumerate)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
