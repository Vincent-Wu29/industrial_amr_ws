#pragma once
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace amr
{
  // 枚举值与 ROS 2 接口中的状态码对应，供快照和 Action 结果使用。
  enum class State : uint8_t
  {
    Idle = 0,
    Pending = 1,
    ToPickup = 2,
    DockPickup = 3,
    WaitLoad = 4,
    ToDropoff = 5,
    DockDropoff = 6,
    WaitUnload = 7,
    Stopping = 8,
    Completed = 9,
    Failed = 10,
    Canceled = 11
  };
  enum class Load : uint8_t
  {
    Empty = 0,
    Loaded = 1,
    Unknown = 2
  };

  enum Error : uint16_t
  {
    Ok = 0,
    InvalidRequest = 100,
    UnknownStation = 101,
    Duplicate = 102,
    Conflict = 103,
    Busy = 104,
    CacheFull = 105,
    NotReady = 200,
    NavUnavailable = 201,
    NavRejected = 202,
    NavFailed = 203,
    NavTimeout = 204,
    NoProgress = 205,
    DockFailed = 300,
    LoadTimeout = 301,
    UnloadTimeout = 302,
    DeviceFailed = 303,
    ConfirmConflict = 304,
    CancelUnconfirmed = 400,
    StopUnconfirmed = 401,
    ClockReset = 402,
    Interrupted = 403,
    LogError = 404,
    UserCanceled = 500
  };

  // 站点位姿使用 map 坐标系（米、弧度），装卸超时使用仿真秒。
  struct Station
  {
    std::string id, type;
    double x{}, y{}, yaw{}, load_timeout{30}, unload_timeout{30};
  };

  // id 是调用方提供的业务任务 ID，uuid 是本次 ROS Action goal 的标识。
  struct Request
  {
    std::string id, source, target, uuid;
  };

  // 保存任务状态、货物状态及其上下文，供查询、反馈和终态归档。
  struct Snapshot
  {
    Request request;
    State state{State::Idle};
    Load load{Load::Unknown};
    // interaction 只在当前装卸窗口有效，随阶段切换生成或清空。
    std::string station, interaction, message;
    uint16_t error{Ok};
    bool requires_operator{true};
    // event_seq 标识领域事件，nav_sequence 区分取货和送货等不同导航段。
    uint64_t event_seq{0}, nav_sequence{0};
    double start_sim{}, start_wall{}, elapsed_sim{}, elapsed_wall{};
    // 未收到当前导航段的反馈时，剩余距离为 NaN。
    float distance{std::numeric_limits<float>::quiet_NaN()};
  };

  // 适配层传入仿真时间、单调墙钟时间和本次检查得到的状态。
  struct Observation
  {
    double sim{}, wall{};
    bool ready{false}, stopped{false}, docked{false}, guard_disabled{false};
  };

  // 字段后缀 _sim 和 _wall 表示采用的时钟，时间预算均以秒计。
  struct Limits
  {
    double pending_wall{10}, nav_sim{180}, response_wall{5}, dock_sim{3}, dock_wall{5}, stop_wall{5},
        task_sim{420}, task_wall{900};
    size_t cache_size{10000};
  };
  // 状态机把需要执行的操作排入队列，由 ROS 适配层按顺序处理。
  enum class EffectType
  {
    EnableGuard,
    DisableGuard,
    SendNav,
    CancelNav,
    Event,
    Terminal
  };

  struct Effect
  {
    EffectType type;
    uint64_t sequence{};
    std::string detail;
    Snapshot snapshot;
  };

  struct Reply
  {
    bool accepted;
    uint16_t code;
    std::string message;
  };

  // 纯 C++ 任务状态机。ROS 适配层串行调用，时间和观测值由调用方传入。
  class MissionCore
  {
  public:
    MissionCore(std::string run_id, std::map<std::string, Station> stations, Limits limits = {});
    // 校验任务并占用执行槽。导航由后续 tick 和运动许可回调推进。
    Reply admit(const Request &request, const Observation &observation);
    // 受理取消后进入停车清理，终态等待下游结果和停车证据。
    Reply cancel(const std::string &task_id, const Observation &observation);
    // 校验装卸确认与当前交互的对应关系，并处理重复请求。
    Reply confirm(const std::string &run, const std::string &task, const std::string &station,
        const std::string &interaction, uint8_t operation, uint8_t outcome, const Observation &observation);
    // 在停车且清理完成时，用操作员确认的状态更新车上货物。
    Reply reconcile(Load load, const Observation &observation);
    // 根据时间和观测推进状态机，处理各阶段超时和停车确认。
    void tick(const Observation &observation);
    // 处理运动许可及 Nav2 的异步响应，sequence 用于关联当前导航段。
    void guard_enabled(uint64_t sequence, bool success, const Observation &observation);
    void nav_response(uint64_t sequence, bool accepted, const Observation &observation);
    void nav_result(uint64_t sequence, bool success, const std::string &detail,
        const Observation &observation, bool context_valid = true);
    void nav_feedback(uint64_t sequence, float distance);
    void fail(uint16_t code, const std::string &message, const Observation &observation);
    void invalidate_context(uint16_t code, const std::string &message, const Observation &observation);
    void log_failed(const Observation &observation);

    const Snapshot &current() const { return current_; }

    std::optional<Snapshot> find(const std::string &id) const;
    std::vector<Effect> take_effects();
    bool active() const;
    bool hold() const;

    Load robot_load() const { return robot_load_; }

    bool unresolved_nav() const { return pending_ || nav_active_; }

    const std::string &run_id() const { return run_; }

    static bool terminal(State state);
    static bool valid_id(const std::string &id);
    static const char *state_name(State state);

  private:
    void transition(State state, const std::string &detail, const Observation &observation);
    void emit(EffectType type, const std::string &detail = "");
    void start_nav(bool pickup, const Observation &observation);
    void stop(uint16_t code, const std::string &message, bool cancel, const Observation &observation);
    void finish(State state, const Observation &observation);
    void update_time(const Observation &observation);
    std::string run_;
    std::map<std::string, Station> stations_;
    Limits limits_;
    Snapshot current_;
    Load robot_load_{Load::Unknown};
    // 按任务 ID 保存本会话已受理任务的最新快照，同时用于阻止 ID 重复使用。
    std::map<std::string, Snapshot> history_;
    // 以任务、站点、交互、操作组成的键保存已受理的装卸结果。
    std::map<std::string, uint8_t> confirmations_;
    std::vector<Effect> effects_;
    // 导航段、领域事件和装卸窗口各自使用独立的递增编号。
    uint64_t sequence_{0}, event_seq_{0}, interaction_seq_{0};
    // 分别跟踪导航响应等待、已接受的导航、许可响应等待以及取消请求是否已发出。
    bool pending_{false}, nav_active_{false}, enable_pending_{false}, cancel_sent_{false};
    // 记录主动取消、故障锁定、日志健康和仿真计时有效性。
    bool cancel_intent_{false}, fault_latched_{false}, log_ok_{true}, clock_invalid_{false};
    // 保存阶段起点、导航发送时刻和上次观测的仿真时刻，用于超时与回拨检查。
    double phase_sim_{0}, phase_wall_{0}, sent_wall_{0}, last_sim_{0};
  };
} // namespace amr
