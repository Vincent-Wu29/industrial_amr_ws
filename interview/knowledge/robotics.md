# 机器人与导航

## Q011 到站判断中的 TF 坐标统一

项目里 A01 的站点坐标在 `map` 坐标系下。如果你读到机器人在 `odom` 坐标系下的位置，能直接拿这个位置和 A01 的坐标比较吗？请说明原因。

### 面试参考回答

不能直接比较。坐标数字是相对于坐标系的原点和轴向定义的，所以 `odom` 下的位置不能直接与 `map` 下的站点坐标做差。

在项目里，我会通过 TF2 获取 `base_footprint` 在 `map` 下的位姿。项目的 TF 链是 `map → odom → base_footprint`，TF2 会沿链得到变换。源码用 `lookupTransform("map", "base_footprint", tf2::TimePointZero)` 获取最新可用变换，确认时间有效后，再计算与 A01 的位置和朝向误差。

### 核心知识点

`lookupTransform(target, source, time)` 获取把 source 中的数据转换到 target 的变换。在本例中 target 是站点所属的 `map`，source 是机器人底盘的 `base_footprint`。如果手里已经有机器人在 `odom` 下的位姿，也可以用对应时刻的 `odom` 到 `map` 变换，将位姿转换到 `map` 再比较。

### 项目中的应用

- [`stations.yaml`](../../src/amr_mission/config/stations.yaml) 声明 `frame_id: map` 并定义 A01 位姿。
- [`MissionNode::observation()`](../../src/amr_mission/src/mission_node.cpp) 使用 TF2 查询底盘在地图坐标系下的位姿并比较位置和朝向，位置和朝向容差分别为 0.18 m 和 0.18 rad。查询异常时，`docked` 保持 false。

### 常见错误

- 直接从不同坐标系的坐标分量计算距离。
- 把 TF 查询的 target 和 source 顺序写反。
- 用缺失或过期的变换认定机器人已经到站。

[完整原始面试记录](../sessions/2026-12-02.md#q011)

## Q012 AMCL 定位修正与 TF 发布权属

在固定地图的业务模式下，AMCL 做了一次定位修正，机器人在 `map` 下的位置发生变化，轮式里程计仍然平滑更新。这次修正应该体现在 TF 链的哪一段？请说明原因。

### 面试参考回答

修正体现在 `map → odom`。差速底盘控制器根据车轮反馈更新 `odom → base_footprint`，给出平滑的局部运动估计，长期运动时可能积累误差。AMCL 利用激光和已知地图更新机器人在地图中的位置，并调整 `map` 和 `odom` 之间的变换。

这样，机器人在 `map` 下的位姿可以得到修正，底盘在 `odom` 下的位姿依然连续。

### 核心知识点

机器人在 `map` 下的位姿由 `map → odom` 和 `odom → base_footprint` 两段变换组合得到。地图本身固定时，定位估计仍会更新，`odom` 与 `map` 的对齐关系因此可以变化。局部控制使用连续的 `odom`，全局位置与站点用 `map` 表达。

### 项目中的应用

- [项目设计方案的 TF 权属](../../AMR_ROS2_项目设计方案.md) 给出业务模式下两段变换的发布者。
- [Nav2 配置](../../src/amr_navigation/config/nav2.yaml) 为 AMCL 设置 `global_frame_id: map`、`odom_frame_id: odom` 并开启 TF 广播。[差速控制配置](../../src/amr_simulation/config/controllers.yaml) 为控制器开启 `odom → base_footprint` 的发布。

### 常见错误

- 用“固定地图”推断 `map → odom` 是静态变换。
- 把定位节点和里程计节点分别负责的 TF 边认反。
- 把地图位姿的跳变直接理解成机器人发生了等量真实运动。

[完整原始面试记录](../sessions/2026-12-02.md#q012)
