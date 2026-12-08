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
