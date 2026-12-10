# 差速底盘轮速与原地转向

## 核心概念

相同轮径且忽略侧滑时，左右轮线速度的均值给出纵向速度，差值决定角速度。

## 底层原理

轮距为 b，线速度 v = (v_R + v_L)/2，角速度 ω = (v_R - v_L)/b。两轮等速反向、右轮向前时，v = 0 且 ω > 0。轮子的角速度等于轮线速度除以半径。

## 使用场景

检查左右轮方向、命令映射及底盘速度是否符合预期。

## 最小代码示例

初始化已运行此最小示例。

```python
left, right, separation = -0.13, 0.13, 0.26
print((right + left) / 2, (right - left) / separation)
```

## 当前项目中的实际应用

`diff_drive_controller` 的配置轮距 0.26 m、轮半径 0.05 m，使用反馈估计里程计并发布 odom TF。 [几何参数和里程计](../../../src/amr_simulation/config/controllers.yaml#L14)

## 常见问题与误区

只说左右轮反向而遗漏等速条件，或混淆轮线速度和轮角速度单位。

## 关联知识点

[TF2 坐标统一与时间可用性](tf-frames-time.md) · [Nav2 速度链路和运动门控](motion-guard.md)

## 来源与验证状态

- 原始问答：[Q022](../../../interview/sessions/2026-12-04.md#q022)。
- 项目事实：已核对相应源码或项目记录，代码基线 a53ab25。
- 通用原理与工具依据：[ros2_control Jazzy 差速控制器](https://control.ros.org/jazzy/doc/ros2_controllers/diff_drive_controller/doc/userdoc.html)。
- 学习者的当前证据见 [掌握记录](../../learning/mastery.md)。

## 最后更新时间

2026-12-10
