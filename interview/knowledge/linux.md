# Linux 与计算机基础

## Q014 用 top 定位高 CPU 进程

在 Ubuntu 上运行 Gazebo 仿真时，系统明显变卡。如果你想确认哪个进程正在占用最多的 CPU，你会在终端里怎么查？

### 面试参考回答

我会运行 `top`，按大写 `P` 按 CPU 占用排序。先看进程列表顶部的 `%CPU`，再用 `PID` 和 `COMMAND` 确认是哪个进程。我会多看几次刷新，确认它是持续占用高，还是偶尔出现一个峰值。

### 核心知识点

`top` 的进程列表会周期刷新，`%CPU` 反映刷新采样期间的 CPU 占用。`PID` 用于区分进程，`COMMAND` 帮助识别进程名。连续看几次可区分短时峰值和持续高占用。

### 项目中的应用

本题是在 Ubuntu 终端排查运行中的 Gazebo 或 ROS 2 进程。项目的正式窄道实验也量化了 CPU，但报表的 `controller_cpu_s` 是控制器进程在一次实验中的累计 CPU 时间。[实验报告](../../docs/experiments/results.md) · [采集脚本](../../src/amr_bringup/scripts/scenario_runner)

### 常见错误

- 只看系统总体 CPU 占用，未核对进程列表。
- 只看进程名，未记录 PID。
- 把单次峰值当成持续高占用。

[完整原始面试记录](../sessions/2026-12-03.md#q014)

## Q015 加载 ROS 2 工作空间环境

在本项目的 Ubuntu 环境里，ROS 2 已经安装，工作空间也已经构建。你刚打开一个新终端，执行 `ros2 run amr_mission task_cli` 却提示找不到 `amr_mission` 包。你会先执行什么命令，让当前终端找到这个包？

### 面试参考回答

我会在构建工作空间根目录运行 `source install/setup.bash`。项目默认 WSL 镜像也可以用绝对路径 `source ~/industrial_amr_ws/install/setup.bash`，当前终端位于哪个目录都可以。加载后我会执行 `ros2 pkg prefix amr_mission`，确认它能解析到工作空间中的安装路径。

### 核心知识点

`source` 在当前 Shell 中执行脚本，让环境变量和 ROS 2 包的搜索路径生效。构建阶段生成 `install/setup.bash`，运行命令的终端需要加载相应工作空间。

### 项目中的应用

项目 README 在 Ubuntu 构建后使用 `source install/setup.bash`，并给出了 WSL 默认构建工作空间的路径。[项目运行说明](../../README.md)

### 常见错误

- 把脚本名记成 `install/bash.sh`。
- 在任意目录使用相对路径 `install/setup.bash`。
- 工作空间已构建后，直接在新 Shell 运行包而漏了加载安装环境。

[完整原始面试记录](../sessions/2026-12-03.md#q015)

## Q029 新终端加载工作空间与查询安装前缀

当前目录是已经构建成功的 ROS 2 工作空间根目录。旧终端能找到 `amr_mission`，新开的 Bash 终端却只能找到 ROS 2 系统包。你会在新终端执行什么命令，让 `ros2 pkg prefix amr_mission` 查到项目的安装路径？

### 面试参考回答

我会在新开的 Bash 中，从工作空间根目录执行 `source install/setup.bash`。`source` 让这个脚本在当前 Shell 中运行，把工作空间的安装前缀加入 ROS 2 的包搜索环境。接着运行 `ros2 pkg prefix amr_mission`，看它解析到的安装前缀是否属于当前这个工作空间。旧终端已加载过这套环境，新终端需要从自己的 Shell 启动流程加载。

### 核心知识点

构建产物和 Shell 搜索环境分别存在。`colcon build` 安装软件包并生成环境脚本，`source` 让脚本的环境变量修改在当前 Bash 及后续子进程里生效。ROS 2 通过 ament 索引从安装前缀查找包，`AMENT_PREFIX_PATH` 是相关搜索变量，`ros2 pkg prefix` 可打印实际命中的前缀。

### 项目中的应用

项目 README 在构建后明确执行 `source install/setup.bash`，并为默认 WSL 工作空间给出绝对路径的加载方式。仓库测试也从 `AMENT_PREFIX_PATH` 查找已安装的 Mission 可执行文件。[构建后加载](../../README.md#L30) · [新终端说明](../../README.md#L45) · [安装路径查询示例](../../src/amr_mission/test/test_ros_integration.py#L114)

### 常见错误

- 用 `bash install/setup.bash` 在子进程里执行，再期待当前终端保留变量修改。
- 在工作空间外使用相对路径 `install/setup.bash`。
- 只确认包名可查，遗漏同名包来自哪个安装前缀。

[完整原始面试记录](../sessions/2026-12-07.md#q029)

## Q035 按 CPU 占用排序并确认进程身份

Ubuntu 上的仿真突然变卡，你想确认是 Gazebo、Nav2 还是别的进程持续占用大量 CPU。你会在终端怎么按 CPU 占用率排序，并确认最忙进程的身份？

### 面试参考回答

我会打开 `top`，按大写 `P` 按 `%CPU` 排序，观察列表顶部的几行。先看 `COMMAND` 和 `PID`，如果只显示简短的进程名，就按 `c` 切换到启动命令行。还可以用 `ps -p <PID> -o pid,args` 查同一个进程的完整启动命令。最后连续观察几次刷新，判断它是在一个采样窗口偶尔冲高，还是同一个 PID 一直占用较多 CPU。

### 核心知识点

`top` 的 `%CPU` 主要反映两次采样间的 CPU 使用率，进程名可重复，PID 可用于确认当前这一个进程。按 `c` 可切换命令名与命令行，辅助判断运行的是 Gazebo、控制器或其他进程。

### 项目中的应用

实时排查可以分别记录 Gazebo 或 ROS 2 节点进程的 PID、命令行和数次 `%CPU`。项目窄道实验另用 `controller_cpu_s` 记录控制器进程在本次运行区间累计的 CPU 秒数，可用于批次比较。[CPU 指标采集](../../src/amr_bringup/scripts/scenario_runner#L346) · [验证记录](../../docs/validation.md)

### 常见错误

- 只看头部总体 CPU 占用，漏看进程列表。
- 只记录进程名，无法区分同名进程。
- 从一次刷新直接推断存在持续高 CPU。

[完整原始面试记录](../sessions/2026-12-08.md#q035)


## Q041 TCP 字节流与 JSON 消息边界

假设调度端通过 TCP 连接下发任务。它连续调用两次 `send()`，每次发送一个 JSON 对象。机器人端如果调用两次 `recv()`，能保证每次都恰好读到一条完整 JSON 吗？请说明原因。

### 面试参考回答

不能保证。TCP 传输的是有序字节流，两次 `send()` 的分界不会作为消息边界传给接收端。`recv()` 读到多少，取决于当时有多少字节可读以及缓冲区能容纳多少字节。比如发送的是 `{"id":1}` 和 `{"id":2}`，机器人第一次可能只收到 `{"id":`，下次才收到 `1}{"id":2}`，也可能一次读到两条。

如果两端约定每条 JSON 只占一行，并以换行符结尾，接收端就可以把每次收到的字节先追加到缓冲区，按换行符取出所有完整消息，再把最后剩下的半条留到下一次读取。

### 核心知识点

TCP 字节顺序和应用消息边界是两回事。拆分或合并读取都符合字节流语义。用换行分帧时要约束 JSON 为单行。需要允许消息跨行时，可使用长度前缀，收到足够字节后再解析对应的 JSON。

### 项目中的应用

项目以 ROS 2 Action `/mission/execute_transport` 接收搬运任务，`events.jsonl` 用于记录任务事件。此题的裸 TCP 与 JSON 约定是调度接口的假设场景。[运输 Action 接口](../../docs/interfaces.md#L7) · [Action 服务端](../../src/amr_mission/src/mission_node.cpp#L215) · [事件日志说明](../../README.md#L162)

### 常见错误

- 假定每次 `send()` 对应对端一次 `recv()`。
- 每次读完直接解析整块字节，遗漏半条 JSON 或同一次读到的额外消息。

[完整原始面试记录](../sessions/2026-12-09.md#q041)

## Q042 区分 TCP 发送成功与应用接单

调度端通过 TCP 给 AMR 下发一条搬运任务，`send()` 返回的字节数等于整条任务消息的长度。调度端能据此把任务标记为“机器人已接单”吗？请说明原因。

### 面试参考回答

不能。`send()` 返回整条消息的长度，表示这些字节已被本机 TCP 栈接收用于发送。即使对端 TCP 确认收到了字节，机器人上的任务程序也可能还没读取消息，或者已经读取，但发现当前有任务在执行，拒绝接单。

我会等机器人应用返回一条带 `task_id` 的受理结果，收到对应任务的明确接受后才标记为“已接单”。任务是否执行成功，继续看最终结果。这个项目里，`/mission/execute_transport` 的 goal 响应就是业务准入结果，运输完成另有 Action result。

### 核心知识点

`send()` 的返回值描述本次调用被本机接受的字节数。TCP ACK 确认传输层字节接收。业务受理需要机器人进程解析请求、检查准入条件，并返回与任务对应的结果。在超时未收到受理响应时，任务可能已在对端受理，调度端只能先视为受理状态未知。

### 项目中的应用

`MissionNode` 的 `/mission/execute_transport` goal 回调调用 `core_->admit()` 判断准入，并根据结果返回 `ACCEPT_AND_EXECUTE` 或 `REJECT`。接口随后分别传递反馈和异步执行结果。[准入分支](../../src/amr_mission/src/mission_node.cpp#L215) · [Action 接口](../../docs/interfaces.md#L7)

### 常见错误

- 把 `send()` 的返回长度当作对端程序已读取的证据。
- 把 TCP ACK 当作任务受理确认。
- 收到接受响应就把任务标记为执行完成。

[完整原始面试记录](../sessions/2026-12-09.md#q042)
