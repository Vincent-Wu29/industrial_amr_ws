#!/usr/bin/env bash
# 每个终端都需 source 此脚本，使客户端、Gazebo 插件与 Nav2 使用同一 ROS 中间件。
if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
  echo 'Source this file: source tools/runtime_env.sh' >&2
  exit 2
fi

amr_runtime_workspace="${AMR_BUILD_WS:-$HOME/industrial_amr_ws}"
if [[ ! -f "$amr_runtime_workspace/.industrial-amr-owned" || ! -f "$amr_runtime_workspace/install/setup.bash" ]]; then
  echo 'Build the owned AMR workspace with tools/wsl_build.sh first' >&2
  return 1
fi

# 已显式选择的 RMW 优先，否则统一使用 Cyclone DDS，再加载 ROS 和项目覆盖层。
export RMW_IMPLEMENTATION="${RMW_IMPLEMENTATION:-rmw_cyclonedds_cpp}"
source /opt/ros/jazzy/setup.bash
source "$amr_runtime_workspace/install/setup.bash"
printf 'AMR runtime: %s, workspace: %s\n' "$RMW_IMPLEMENTATION" "$amr_runtime_workspace"
