# 任务节点写入 JSONL 后发布的事件，使用 run_id 与 event_seq 关联日志。
builtin_interfaces/Time stamp
string run_id
string task_id

# 记录发起请求的 ROS Action goal UUID，适用于用相同业务 ID 重试的请求。
unique_identifier_msgs/UUID request_goal_uuid
uint64 event_seq
string event_type
uint8 state
uint16 error_code
string detail
