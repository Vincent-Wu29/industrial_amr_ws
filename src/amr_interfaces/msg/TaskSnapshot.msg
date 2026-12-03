# 任务状态码与 MissionCore::State 对应，STOPPING 表示正在等待下游清理和停车。
uint8 IDLE=0
uint8 PENDING=1
uint8 NAVIGATING_TO_PICKUP=2
uint8 DOCKING_AT_PICKUP=3
uint8 WAITING_FOR_LOAD=4
uint8 NAVIGATING_TO_DROPOFF=5
uint8 DOCKING_AT_DROPOFF=6
uint8 WAITING_FOR_UNLOAD=7
uint8 STOPPING=8
uint8 COMPLETED=9
uint8 FAILED=10
uint8 CANCELED=11

# 独立的货物状态。装卸被中断时可能变为 UNKNOWN，需人工核对。
uint8 EMPTY=0
uint8 LOADED=1
uint8 UNKNOWN=2

# run_id 标识会话，task_id 用于业务查询，ROS goal UUID 用于定向取消。
string run_id
string task_id
unique_identifier_msgs/UUID transport_goal_uuid
uint8 state
string source_station
string target_station
string current_station

# 当前装卸窗口的关联 ID，离开窗口后清空。
string interaction_id
uint8 load_state
uint16 error_code
string message
bool requires_operator

# 对应本会话 JSONL 中已提交的事件序号，查询终态时使用终态序号。
uint64 event_seq
float64 elapsed_sim_s
float64 elapsed_wall_s
float32 distance_remaining_m
