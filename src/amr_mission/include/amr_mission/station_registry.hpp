#pragma once
#include "amr_mission/mission_core.hpp"
#include <string>

namespace amr
{
  // 节点启动时加载并验证站点与地图，之后按站点 ID 只读查询。
  class StationRegistry
  {
  public:
    StationRegistry(
        const std::string &stations_file, const std::string &map_file, double safety_padding = 0.12);

    const std::map<std::string, Station> &stations() const { return stations_; }

    const std::string &map_id() const { return map_id_; }

  private:
    std::map<std::string, Station> stations_;
    // 站点配置和地图 YAML 必须声明相同的地图 ID。
    std::string map_id_;
  };
} // namespace amr
