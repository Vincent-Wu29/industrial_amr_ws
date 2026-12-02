# C++

## Q006 const 引用与任务快照

`MissionCore::current()` 返回 `const Snapshot&`。调用方能把这个引用保存起来，当作某一时刻的任务快照吗？请结合项目中 `current_` 的更新方式说明。

### 面试参考回答

保存这个引用之后，读到的仍然是 Core 里的同一个 `current_` 对象。`transition()` 会就地更新它的状态。新任务准入时，`current_ = Snapshot{}` 也是对这个成员做赋值。因此之后读这个引用，可能看到更新后的状态，甚至看到新任务。

`const` 只约束我通过这个引用的写操作。要保留当时的任务信息，可以用 `auto snapshot = core.current();` 复制一份。`MissionNode` 在准备时钟回拨的日志时，就是先复制，然后只改副本里的错误码。

### 核心知识点

`const auto& view = core.current();` 得到对当前任务对象的只读引用。`auto snapshot = core.current();` 创建独立的 `Snapshot` 对象。后续对 `current_` 的赋值和字段更新会通过引用反映出来，按值保存的副本保留复制时的内容。

### 项目中的应用

- [`mission_core.hpp`](../../src/amr_mission/include/amr_mission/mission_core.hpp) 定义 `current()` 返回对成员 `current_` 的 const 引用。
- [`mission_core.cpp`](../../src/amr_mission/src/mission_core.cpp) 中，`transition()` 修改 `current_.state`，`admit()` 重置成员并填入新任务。
- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 里的时钟回拨分支先执行 `auto snapshot = core_->current();`，再设置副本的错误码并记录日志。

### 常见错误

- 把通过引用的只读访问理解成对象永久不变。
- 把 `current_ = Snapshot{}` 理解成改变了引用的绑定。
- 在记录历史状态时保存引用，之后日志读到了更新后的状态。

[完整原始面试记录](../sessions/2026-12-02.md#q006)

## Q007 并行回调中的快照复制

假设项目改成允许 `MissionCore::tick()` 和读取当前任务的回调并行执行。读取侧用 `auto snapshot = core_->current();` 按值复制，能保证这次读取是线程安全的吗？请说明原因。

### 题意说明

回调就是某个事件发生时，由 ROS 2 调用的一段代码。这题里的读回调可以用 `/mission/get_transport` 理解。客户端拿着 `task_id` 来查询时，ROS 2 执行注册给这个 Service 的处理函数。项目实际在该函数内调用 `core_->find(task_id)`，找到任务后返回快照。题目假设有一段类似的查询处理代码，使用 `core_->current()` 复制当前任务。

写操作来自另一段代码。每隔 200 毫秒，定时器回调会调用 `core_->tick()`，更新当前任务。题目的假设是这次更新可以和查询在两个线程里同时发生。

### 面试参考回答

按值复制无法保证这次读取的线程安全。`auto snapshot = core_->current();` 要先读取原对象 `current_`，才能创建独立的 `Snapshot`。如果同一时刻另一个线程在 `tick()` 中写 `current_.elapsed_wall`，而复制正在读这个普通字段，又没有同步，这就是 C++ 的数据竞争，行为未定义。

现在项目用单线程 Executor，让这些回调依次执行。如果要允许并行，可以用同一把互斥锁保护对共享状态的读写，并在锁内完成快照复制。

### 核心知识点

把复制拆成两步理解。第一步是读共享对象并构造副本，必须保证读时有同步。第二步是使用已经得到的独立副本，后续对源对象的更改不会改变副本。

### 项目中的应用

- [`mission_node.cpp`](../../src/amr_mission/src/mission_node.cpp) 注册 `/mission/get_transport` 的查询回调，并用 200 ms 定时器调用 `core_->tick()`。实际 `main()` 使用 `rclcpp::spin()`。
- [`mission_core.cpp`](../../src/amr_mission/src/mission_core.cpp) 的 `find()` 会按值返回活动任务或历史任务，`tick()` 会写入当前任务的耗时，并可能切换状态。

### 常见错误

- 只考虑完成复制后的副本独立性，忽略复制过程中的源对象读取。
- 只锁住查询侧，遗漏状态机写入也需要通过同一个同步机制。
- 把题设并行当成当前节点的执行方式，遗漏当前 `rclcpp::spin()` 的串行执行。

[完整原始面试记录](../sessions/2026-12-02.md#q007)
