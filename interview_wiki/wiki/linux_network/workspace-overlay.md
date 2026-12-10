# ROS 2 工作空间加载与安装前缀

## 核心概念

构建生成安装树，当前 Shell 还需要加载工作空间环境。

## 底层原理

`source` 在当前 Bash 执行 setup 脚本，使相关路径可被后续命令继承。包前缀可核对是否实际使用预期工作空间。

## 使用场景

新终端找不到 `amr_mission` 或同名包解析到了另一套前缀。

## 最小代码示例

从已构建的工作空间根目录执行。本轮未运行。

```bash
source install/setup.bash
ros2 pkg prefix amr_mission
```

## 当前项目中的实际应用

README 给出构建后加载和 WSL 新终端的路径用法。示例从安装工作空间根目录运行。 [安装环境](../../../README.md#L35) · [WSL 新终端](../../../README.md#L48)

## 常见问题与误区

输入 `install/bash.sh`，或在子进程执行脚本后期待父 Shell 环境改变。

## 关联知识点

[DDS 域和 ROS 2 CLI daemon](../ros2/dds-discovery.md) · [Linux 持续高 CPU 进程排查](process-cpu.md)

## 来源与验证状态

- 原始问答：[Q015](../../../interview/sessions/2026-12-03.md#q015) · [Q029](../../../interview/sessions/2026-12-07.md#q029)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[colcon 环境脚本](https://colcon.readthedocs.io/en/released/developer/environment.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
