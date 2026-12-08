# Python

## Q016 逐行筛选大 JSONL 日志

项目的 `events.jsonl` 每行是一条 JSON 事件。如果这个日志很大，你要用 Python 找出指定 `task_id` 的事件，会怎样读取和筛选这个文件？

### 面试参考回答

我会用 `with open(..., encoding="utf-8")` 打开日志，然后用 `for line in log` 逐行读。每行调用 `json.loads(line)` 得到一条事件，再用 `event.get("task_id")` 和目标 ID 比较，匹配的就立即输出。这样只需要保留当前处理的一条记录。

```python
import json

target_task_id = "TASK-001"

with open("events.jsonl", encoding="utf-8") as log:
    for line in log:
        event = json.loads(line)
        if event.get("task_id") == target_task_id:
            print(event)
```

### 核心知识点

JSONL 用换行分隔独立的 JSON 对象。直接迭代文件可以逐行读取，而 `read()` 和 `readlines()` 会把整份内容或所有行读入内存。按行解析后直接输出匹配项，内存主要跟单条记录大小相关。

### 项目中的应用

`MissionNode::record()` 每次写入一个带 `task_id`、`run_id` 和 `event_type` 等字段的 JSON 对象，再写换行并 flush。项目统计脚本对事件按行解析，使用 `run_id` 和 `task_id` 组合区分任务。它目前先读入单个日志文件再分行。本题的大文件过滤采用文件迭代。[事件写入](../../src/amr_mission/src/mission_node.cpp) · [统计脚本](../../src/amr_bringup/scripts/metrics_report)

### 常见错误

- 对整份 JSONL 一次调用 `json.load()`，把多个独立对象当成一个 JSON 文档。
- 先用 `readlines()` 读入所有行，或把所有匹配行一直积累在内存。

[完整原始面试记录](../sessions/2026-12-03.md#q016)

## Q017 JSONL 坏行定位与跳过

如果 `events.jsonl` 中某一行损坏，`json.loads(line)` 解析失败，你会怎样让脚本记录坏行的行号，并继续处理后面的有效行？

### 面试参考回答

我会用 `enumerate(log, start=1)` 逐行拿到行号，把 `json.loads(line)` 放进循环内的 `try`。捕获 `json.JSONDecodeError` 时记录行号和错误信息，然后 `continue`。能解析的事件继续进入后续处理。

```python
import json
import sys

with open("events.jsonl", encoding="utf-8") as log:
    for line_no, line in enumerate(log, start=1):
        try:
            event = json.loads(line)
        except json.JSONDecodeError as exc:
            print(f"第 {line_no} 行解析失败：{exc.msg}", file=sys.stderr)
            continue

        print(event)
```

### 核心知识点

异常捕获的范围决定恢复粒度。把 `try` 放在每次解析的位置，便于把失败限制在单行。捕获 `JSONDecodeError` 可以让其他类型的异常仍正常暴露。

### 项目中的应用

项目的 `metrics_report` 通过 `enumerate(..., 1)` 获取行号，收到 `JSONDecodeError` 时记录文件路径、行号和原因，并继续处理事件。脚本还会检查事件序列和终态。[统计脚本](../../src/amr_bringup/scripts/metrics_report)

### 常见错误

- 用整份文件范围的异常捕获，第一条坏行使循环提前结束。
- 报错时没有行号，或从 0 编号导致报告难以对照文件。
- 用宽泛异常把字段处理等其他错误也吞掉。

[完整原始面试记录](../sessions/2026-12-03.md#q017)

## Q036 逐行筛选 JSONL 并输出事件类型

有一个很大的 `events.jsonl`，每行都是合法的 JSON 事件，包含 `task_id` 和 `event_type`。请写一段 Python 代码，逐行读取文件，只打印 `task_id` 为 `TASK-001` 的事件的 `event_type`。

### 面试参考回答

我会直接迭代打开的文件，每次解析一行。当前事件的任务 ID 匹配时，立即打印它的事件类型。下面假设在日志所在目录运行。

```python
import json

with open("events.jsonl", encoding="utf-8") as events:
    for line in events:
        event = json.loads(line)
        if event["task_id"] == "TASK-001":
            print(event["event_type"])
```

### 核心知识点

JSONL 每一行可单独解析。`json.loads()` 把 JSON 对象解析成 Python 字典，题设保证两个字段存在，可以用键直接索引。逐行读取后当场输出，不需要把匹配记录累积起来。处理单条记录所需的内存主要由该条记录的大小决定。

### 项目中的应用

任务节点写出的 `events.jsonl` 包含 `task_id` 和 `event_type`。项目统计脚本同样按字典键访问这两个字段；它的读取方式服务于自身的批量统计，大文件筛选示例使用文件迭代。[事件写入](../../src/amr_mission/src/mission_node.cpp#L372) · [统计脚本字段读取](../../src/amr_bringup/scripts/metrics_report#L47)

### 常见错误

- 对 Python 字典使用点号取 JSON 字段。
- 把整条字典打印出来，遗漏只输出指定字段的要求。
- 用根目录绝对路径指代当前目录里的日志。

[完整原始面试记录](../sessions/2026-12-08.md#q036)

## Q037 JSONL 坏行的行号与标准错误

现在同一份 `events.jsonl` 可能混入损坏的 JSON 行。请修改刚才的程序，遇到坏行时把行号和解析错误写到标准错误，并继续筛选后面的事件。

### 面试参考回答

从 1 开始给文件行编号。解析失败时把行号和异常写到标准错误，然后跳过本行。有效且匹配 ID 的记录继续输出事件类型。参考代码假设在日志所在目录运行。

```python
import json
import sys

with open("events.jsonl", encoding="utf-8") as events:
    for line_no, line in enumerate(events, start=1):
        try:
            event = json.loads(line)
        except json.JSONDecodeError as exc:
            print(f"第 {line_no} 行解析失败：{exc}", file=sys.stderr)
            continue

        if event["task_id"] == "TASK-001":
            print(event["event_type"])
```

### 核心知识点

`enumerate(iterable, start=1)` 逐个产生 `(序号, 元素)`。`JSONDecodeError` 对应文本解析失败，参数类型错误则会触发 `TypeError`。让 `try` 在循环中只包住解析，可以跳过一条坏数据。标准输出保留给结果，诊断写入标准错误。

### 项目中的应用

项目的 `metrics_report` 也以 `line_no, line` 解包并在坏行后继续。该脚本把诊断追加到 `problems`，本题的终端筛选代码把诊断写到标准错误。[项目坏行处理](../../src/amr_bringup/scripts/metrics_report#L33)

### 常见错误

- 写反 `enumerate` 的解包顺序。
- 从 0 开始报告面向人工阅读的文件行号。
- 把报错写进标准输出，混入待处理的事件类型。

[完整原始面试记录](../sessions/2026-12-08.md#q037)
