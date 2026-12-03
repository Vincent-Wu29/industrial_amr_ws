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
