# 最小实践任务

状态均为 **待开始**。开始实践时选择一项，保存实际测试命令、运行时间、版本和输出路径。个人代码可在 interview_wiki/sandbox/Pxx/ 编写。结果和验收依据追加到 [实验证据](../raw/experiments/index.md)。项目报告和示例检查可作参考。

## P01 DDS 图发现对照（25 分钟，P0）

- 场景：同一主机的两个终端加载了同一工作空间，一个发现不了另一个发布的话题。
- 目标：定位域隔离并区分节点发现与 CLI daemon 查询。
- 模块：[项目启动环境](../../README.md#L48)、[域注入](../../src/amr_bringup/scripts/scenario_runner#L618)。在 Jazzy 终端用独立调试话题，无需启动全套仿真。
- 知识范围：进程环境、ROS_DOMAIN_ID、RMW_IMPLEMENTATION、普通查询与直接查询。
- 实现要求：在两终端准备一个自己的调试话题。做域相同、域不同两组测试，保持其他环境相同。记录实际环境、话题名和查询方式。
- 测试方法：两组分别运行普通与直接查询，给发现留足时间。保留各自输出和终端配置。
- 预期结果：域不同的调试节点互不可见。对齐域后直接查询恢复可见，已有 daemon 的行为根据实际输出解释。
- 验收：两组实验各保留可复查的命令和输出，能据此解释哪个终端的哪项环境导致差异。
- 验收追问：场景运行脚本为子进程另设域后，为什么终端里的变量值可能不能代表仿真节点的设置？

## P02 回调时间线（45 分钟，P0）

- 场景：查询服务在定时器运行期间是否可以执行。
- 目标：用日志重叠区间判断并发约束，区分组和工作线程。
- 模块：[查询服务](../../src/amr_mission/src/mission_node.cpp#L163)、[任务定时器](../../src/amr_mission/src/mission_node.cpp#L243)；实验以隔离测试节点模拟。
- 知识范围：多线程执行器、默认互斥组、独立互斥组、线程 ID、单调时钟。
- 实现要求：让定时器提供稳定的长回调窗口。在测试节点和客户端分别记录请求时刻、两个回调的进入/退出时间和线程 ID。只改变回调组配置，保持执行器为两线程。
- 测试方法：分别为同默认组与独立组各运行至少 3 次；保证客户端在定时器窗口内发出查询。
- 预期结果：同组两个执行区间无重叠，独立组在两回调都就绪时可以观察到重叠。
- 验收：两组输出能逐次重建时间线；结论引用执行区间，线程 ID 用于辅助解释。
- 验收追问：若把这套分组直接用到 MissionNode，怎样保护任务快照的读写？

## P03 取消及晚导航响应（50 分钟，P0）

- 场景：取消受理时 Nav2 仍未回复是否接受 goal。
- 目标：用状态和事件证明拒绝、晚接受和未决超时的不同终局。
- 模块：[MissionCore](../../src/amr_mission/src/mission_core.cpp#L159)、[ROS 集成夹具](../../src/amr_mission/test/test_ros_integration.py#L150)。
- 知识范围：goal 代次、handle、STOPPING、停车观测、墙钟清理预算。
- 实现要求：用隔离 C++ 夹具或本地 ROS 测试夹具运行两条时间线。覆盖在清理窗口内晚接受且结束，以及到清理期限仍未收到确认。先写预期时序，再选夹具操作。
- 测试方法：捕获取消受理、STOPPING、下游回执或超时、终态和错误码。可用虚拟时间驱动 Core，用 ROS 夹具时另记使用的时钟。
- 预期结果：晚接受分支在满足所有清理条件后进入 CANCELED；仍未决的分支进入 FAILED 并给出对应错误。
- 验收：每条时间线有可重复的命令和证据，能证明 CANCELED 前的停车与下游终态，能解释 FAILED 对应原因及是否锁定故障。
- 验收追问：若 Nav2 明确拒绝晚 goal，哪些条件仍要满足才可以完成清理？

### P03 首次实践

2026-12-11 安排，预计 20 分钟，状态为待开始。先做「收到取消回执后，导航终态超时」这一条路径，补 [Q050](../raw/interviews/2026-12-10.md#q050) 和 [Q053](../raw/interviews/2026-12-11.md#q053) 的取证缺口。沿用 [ROS 集成测试](../../src/amr_mission/test/test_ros_integration.py#L170) 的假 Nav2，在已构建项目的 Ubuntu 24.04 / ROS 2 Jazzy 环境运行。夹具使用独立 DDS 域和临时产物目录。

```bash
cd ~/industrial_amr_ws
source /opt/ros/jazzy/setup.bash
source install/setup.bash
export RMW_IMPLEMENTATION=rmw_cyclonedds_cpp
run_dir="$(mktemp -d)"
pytest -q -p no:cacheprovider --basetemp "$run_dir/pytest" \
  src/amr_mission/test/test_ros_integration.py::test_cancel_rejected_without_terminal_fails_hold
find "$run_dir/pytest" -type f -name events.jsonl
```

1. 用同一个 `run_id`、`task_id=TASK-1` 和 `nav_sequence`，按 `event_seq` 找到 `STOPPING`、`nav_cancel_response` 和 `terminal`。确认同代的 `nav_result` 到 `terminal` 仍未出现，记录最终的 `FAILED/400`。
2. 在同一 `run_id` 下找到 `SECOND` 的 `admission_rejected`，记录错误码 `200` 和 `detail`。对照[清理超时](../../src/amr_mission/src/mission_core.cpp#L401)和[准入检查](../../src/amr_mission/src/mission_core.cpp#L93)，解释活动任务结束后 `HOLD` 为何仍会拦截新任务。
3. 确认测试通过，保留自己的运行日期、源码版本、测试命令与输出路径。提交一张四行证据表（`STOPPING`、取消回执、旧任务终态、新任务拒绝），每行注明 `event_seq`、任务 ID 和关键值。口述在截止前应如何用 `nav_result` 和停车或门控证据区分 `400` 与 `401`。

## P04 JSONL 排障工具（30 分钟，P1）

- 场景：从包含多任务和坏行的日志中定位目标任务事件。
- 目标：自主实现逐行筛选和诊断，分别测试 stdout 和 stderr。
- 模块：[Mission JSONL 格式](../../src/amr_mission/src/mission_node.cpp#L371)。
- 知识范围：文件迭代、enumerate、json.loads、JSONDecodeError、字段和流。
- 实现要求：接收日志路径和任务 ID；输出匹配项的 event_type；报告坏行号及解析错误后继续。对缺字段 JSON 事先定义处理方式。
- 测试方法：构造含不同 task_id、目标任务多行、坏 JSON 行和缺字段的最小文件，分别重定向 stdout、stderr。再检查大文件处理方式。
- 预期结果：stdout 只有指定任务的事件类型及原有顺序，stderr 给出按 1 起算的坏行号，后续好行照常处理。
- 验收：样本和命令可复跑，两条输出与预期逐行一致，处理路径逐行读文件。
- 验收追问：如果输入提取自 TCP 连接，在哪一步才能调用 json.loads？
