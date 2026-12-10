# Linux 持续高 CPU 进程排查

## 核心概念

区分短时峰值、持续高占用和单次运行的累计 CPU 秒数。

## 底层原理

`top` 按采样区间刷新。大写 P 排 CPU，PID 与完整命令行标识进程。

## 使用场景

Gazebo 仿真卡顿时定位控制器、Gazebo 或其他进程。

## 最小代码示例

Linux 命令示意。本轮未运行。

```bash
top
# 在 top 中按 P 排序，再按 c 切换命令行。
```

## 当前项目中的实际应用

`scenario_runner` 另有 `controller_cpu_s` 累计指标。该指标可阅读实验报告对比。 [CPU 采集](../../../src/amr_bringup/scripts/scenario_runner#L346) · [实验 CPU 指标](../../../docs/experiments/results.md#L17)

## 常见问题与误区

从一次采样断言长期高负载，或只记进程名而漏掉 PID。

## 关联知识点

[ROS 2 工作空间加载与安装前缀](workspace-overlay.md) · [第二单被拒的集成验证](../engineering/integration-admission-test.md)

## 来源与验证状态

- 原始问答：[Q014](../../../interview/sessions/2026-12-03.md#q014) · [Q035](../../../interview/sessions/2026-12-08.md#q035)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[procps-ng top(1) 手册](https://man7.org/linux/man-pages/man1/top.1.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
