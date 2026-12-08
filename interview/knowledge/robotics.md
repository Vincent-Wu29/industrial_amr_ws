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

## Q022 差速底盘的轮速与原地转向

在这个 AMR 项目里，底盘收到一条 `linear.x = 0`、`angular.z > 0` 的速度指令。左右驱动轮会分别朝哪个方向转，车体会怎么运动？

### 面试参考回答

左轮向后，右轮向前，两轮转速大小相同。车体没有前后平移，从上往下看，会绕两个驱动轮轴线的中点逆时针原地转，也就是向左转。

差速底盘的前向速度等于两侧轮子线速度的平均值，绕竖直轴的角速度等于右轮线速度减左轮线速度，再除以轮距。现在前向速度为零，所以两轮线速度相加为零。角速度为正，要求右轮线速度大于左轮线速度，因此右轮前转、左轮后转。项目由 `diff_drive_controller` 根据车体速度和轮距、轮半径计算轮关节速度。

### 核心知识点

令 `v` 为车体前向速度，`ω` 为偏航角速度，`b` 为两轮中心距，`vL` 和 `vR` 为两轮沿车体前向的线速度。`v = (vL + vR) / 2`，`ω = (vR − vL) / b`。因此 `v = 0` 时，`vL = −ωb/2`，`vR = +ωb/2`。轮关节角速度是各自轮线速度除以轮半径。ROS 常用车体坐标取 x 向前、y 向左、z 向上，正偏航按右手定则判断。结论描述理想运动或指令目标，瞬时实际响应还取决于初始速度、控制器限加速度及接地情况。

### 项目中的应用

`controllers.yaml` 配置 `left_wheel_joint` 和 `right_wheel_joint`，轮距为 `0.26 m`，轮半径为 `0.05 m`。URDF 中左轮位于 `y = +0.13 m`、右轮位于 `y = −0.13 m`，驱动关节提供速度命令接口。[差速控制器配置](../../src/amr_simulation/config/controllers.yaml#L9) · [车轮模型和关节](../../src/amr_description/urdf/amr.urdf.xacro#L13)

### 常见错误

- 从车轮侧面观察时，用未经约定的顺时针、逆时针描述两个轮子。沿车体前向说明轮子的滚动方向即可。
- 把轮子的线速度和轮关节角速度混用，换算时漏掉轮半径。
- 将原地旋转的结论直接用来描述有初始速度时的瞬态。

[完整原始面试记录](../sessions/2026-12-04.md#q022)

## Q024 AMCL 已知地图定位与 SLAM 建图

仓库已有一张保存好的地图。AMR 重启后只需要确定自己在这张地图中的位置。在这个项目里，你会启动 SLAM Toolbox 还是 AMCL？请说明理由。

### 面试参考回答

这个场景我会用 AMCL。仓库地图已经保存，机器人现在要估计的是自己在这张地图里的位置和朝向。项目的导航和运输模式会先启动 `map_server` 加载地图，再由 AMCL 做定位。

AMCL 用里程计提供的相对位移和转角预测可能的位姿，再把当前激光扫描与地图对比，给更符合观测的位姿更高权重。得到地图下的位姿估计后，它发布 `map → odom` 来对齐地图和里程计坐标系。如果任务是第一次进入环境建图，项目则使用 SLAM Toolbox 的建图模式，边估计位姿边建立地图。

### 核心知识点

已知地图定位的输入是固定地图、激光观测和里程计运动估计。AMCL 用粒子表示可能的机器人位姿，运动模型负责推算，激光观测负责修正。里程计的连续性使局部运动可跟踪，地图特征给定位提供固定参考。项目配置的 AMCL 初始位姿用于初始化粒子，并提供定位估计的起点。SLAM Toolbox 配置为 `mode: mapping`，该模式同时估计位姿和地图。

### 项目中的应用

`system.launch.py` 在建图模式启动 SLAM Toolbox，在导航和运输模式启动 `map_server` 和 AMCL。`nav2.yaml` 配置 `/scan`、`map` 与 `odom` 坐标系、差速运动模型及初始位姿。`slam.yaml` 启用 `mode: mapping`。[模式分支](../../src/amr_bringup/launch/system.launch.py#L142) · [AMCL 参数](../../src/amr_navigation/config/nav2.yaml#L1) · [SLAM Toolbox 参数](../../src/amr_navigation/config/slam.yaml#L10)

### 常见错误

- 只提里程计，漏掉激光与已知地图提供的观测约束。
- 把配置的初始位姿当成 AMCL 的最终定位结果。
- 混淆新建地图的任务和已有地图上的位姿估计。

[完整原始面试记录](../sessions/2026-12-04.md#q024)

## Q031 固定地图下 AMCL 的 TF 发布权属

固定地图模式下，TF 检查显示 `odom → base_footprint` 正常，但 `map → odom` 缺失。你会优先检查哪个节点？请说明它为什么负责这段变换。

### 面试参考回答

我会先查 `/amcl`。在固定地图模式里，AMCL 结合激光扫描、已知地图和里程计运动估计，得到车体在 `map` 下的位置和朝向。底盘控制器已经给出车体在 `odom` 下的位姿。AMCL 对照这两份位姿，求出 `map → odom`，两段变换一组合，就能得到机器人在地图中的位姿。全局修正发生在 `map → odom`，底盘继续发布连续的 `odom → base_footprint`。

具体排查时，我会确认 `/amcl` 已经进入 active，收到了地图和新鲜的 `/scan`，并有合适的初始位姿，再检查 `/amcl_pose` 和 `tf_broadcast` 配置。

### 核心知识点

`map → base_footprint` 由 `map → odom` 和 `odom → base_footprint` 组合得到。用齐次变换写，`T_map_odom = T_map_base × inverse(T_odom_base)`。AMCL 发布的对齐关系可以随定位结果更新，底盘负责维护能连续跟踪车辆运动的局部 `odom` 坐标系。

### 项目中的应用

`system.launch.py` 的固定地图分支启动 `map_server` 与 AMCL。`nav2.yaml` 的 AMCL 参数包括 `/scan`、`global_frame_id: map`、`odom_frame_id: odom`、初始位姿与 `tf_broadcast: true`。差速控制器以 `enable_odom_tf: true` 发布 `odom → base_footprint`。[启动分支](../../src/amr_bringup/launch/system.launch.py#L149) · [AMCL 参数](../../src/amr_navigation/config/nav2.yaml#L1) · [差速控制配置](../../src/amr_simulation/config/controllers.yaml#L17)

### 常见错误

- 把地图固定等同于 `map → odom` 固定。
- 用“修正里程计”暗示 AMCL 会直接改写底盘 TF 或 `/odom`。
- 只看到 `odom → base_footprint` 正常就认为地图下位姿也已经可用。

[完整原始面试记录](../sessions/2026-12-08.md#q031)
