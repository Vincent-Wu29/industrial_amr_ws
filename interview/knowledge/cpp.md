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

## Q027 unique_ptr 的独占所有权和拷贝限制

项目的 `MissionNode` 用 `std::unique_ptr<MissionCore>` 保存 `core_`。如果在成员函数里写 `auto backup = core_;`，这行能编译通过吗？为什么？

### 面试参考回答

不能通过。`backup` 的类型会被推导为 `std::unique_ptr<MissionCore>`，这里用左值 `core_` 初始化它，需要调用拷贝构造函数。`std::unique_ptr` 的拷贝构造被删除，因为它表达对对象的独占所有权。这个项目里它由 `MissionNode` 成员持有，释放时负责销毁 `MissionCore`。如果我只要在当前函数访问对象，可以在对象还有效时通过 `*core_` 绑定引用，引用不会取得所有权。

### 核心知识点

所有权决定由谁负责释放资源，访问由指针或引用完成。`std::unique_ptr` 可以和借用的原始指针或引用同时存在。借用者需要保证被访问的对象活得足够久。`auto backup = core_;` 中的等号是初始化语法，因此这里涉及拷贝构造。

### 项目中的应用

`MissionNode` 构造时用 `std::make_unique<amr::MissionCore>` 初始化成员 `core_`，之后通过该成员调用任务核心。在本机用 C++17 最小示例验证了直接复制被编译器拒绝，借用引用能编译。[构造位置](../../src/amr_mission/src/mission_node.cpp#L110) · [成员声明](../../src/amr_mission/src/mission_node.cpp#L619)

### 常见错误

- 把独占释放责任说成任何其他指针都无法指向该对象。
- 将声明时带等号的初始化说成调用拷贝赋值。
- 把借用指针当成可以延长对象生命周期。

[完整原始面试记录](../sessions/2026-12-07.md#q027)

## Q028 unique_ptr 移动构造后的回调访问

假设 `core_` 当前持有一个 `MissionCore`，把上一题的语句改成 `auto backup = std::move(core_);`。如果之后定时器回调仍执行 `core_->tick(o)`，会发生什么？请说明原因。

### 面试参考回答

这行可以编译。`std::move(core_)` 允许用移动构造初始化 `backup`，它接管原来的 `MissionCore`。对这里的 `std::unique_ptr` 移动构造而言，移动后的 `core_` 保证为空。机器人任务的定时器如果仍调用 `core_->tick(o)`，就会通过空指针访问对象，属于未定义行为，可能崩溃。

如果 `backup` 是局部变量，它离开作用域时还会销毁它持有的 `MissionCore`。项目里的定时器依赖成员 `core_`，所以临时读取状态只需要借用对象，或按值保存需要的数据。

### 核心知识点

`std::move` 将表达式转换为可移动的值类别，真正的所有权转移发生在 `unique_ptr` 的移动构造里。此处源指针为空，目标指针保存原对象地址，被管理对象没有被重新构造。源 `unique_ptr` 对象仍能检查是否为空，也可以重新赋值。通过空的 `unique_ptr` 访问对象违反访问前提，后果是未定义行为。

### 项目中的应用

项目在构造时创建成员 `core_`，定时器调用 `core_->tick(o)`。首段属于题设改动，实际项目中这里的成员并未被移出。本机 C++17 最小程序验证了源为空、目标仍持有原地址且通过目标访问正常。[成员声明](../../src/amr_mission/src/mission_node.cpp#L619) · [定时器调用](../../src/amr_mission/src/mission_node.cpp#L274)

### 常见错误

- 把 `std::move` 当成直接执行移动的函数，漏掉随后的移动构造。
- 认为移动智能指针会把被管理对象移动到另一个地址。
- 认为源还能解引用，或把未定义行为说成必然抛出某个异常。

[完整原始面试记录](../sessions/2026-12-07.md#q028)

## Q040 按值复制共享任务快照时的数据竞争

假设任务查询回调和任务定时器现在确实可以并行。查询时用 `auto snapshot = core_->current();` 按值拷贝，定时器可能同时改写 `current_`。这次按值拷贝能保证查询线程安全吗？请说明原因。

### 面试参考回答

不能保证。`current()` 返回 `current_` 的引用，构造 `snapshot` 时，拷贝构造仍要读取原对象的字段。例如定时器正在写 `current_.elapsed_wall`，复制恰好也在读这个字段，两次访问没有同步，就发生了数据竞争，C++ 的行为未定义。

如果确实要允许回调并行，我会用同一把锁保护这份共享状态的所有读写，在持锁期间完成复制，释放锁后再使用得到的独立 `snapshot`。

### 核心知识点

数据竞争需要对同一内存位置有冲突访问，至少一个访问是写，且普通非原子访问之间没有适当的同步顺序。副本独立性是在安全完成复制之后才有意义的性质。`const` 引用限制通过该引用修改对象，其他持有者仍可能写入原对象。

### 项目中的应用

`current()` 返回 `const Snapshot &`。`tick()` 可以改写 `current_` 的耗时和状态，服务中的 `find()` 也可能复制当前快照。现有 `MissionNode` 用单线程执行器串行处理题中两个回调。若改为并行，需要针对共享状态明确同步方案。[引用返回](../../src/amr_mission/include/amr_mission/mission_core.hpp#L158) · [耗时字段写入](../../src/amr_mission/src/mission_core.cpp#L58) · [查询回调](../../src/amr_mission/src/mission_node.cpp#L163) · [执行入口](../../src/amr_mission/src/mission_node.cpp#L662)

### 常见错误

- 只考虑复制后的副本独立性，漏掉拷贝构造正在读取源对象。
- 以为 `const` 引用能阻止其他线程修改原对象。
- 只对读取端加锁，其他写入端继续直接访问。

[完整原始面试记录](../sessions/2026-12-08.md#q040)

## Q047 unique_ptr 转移所有权与对象销毁时机

假设 `MissionNode` 的 `core_` 是持有一个有效 `MissionCore` 对象的 `std::unique_ptr`。某个成员函数执行 `auto owner = std::move(core_);`，随后函数返回，局部变量 `owner` 离开作用域。原来的 `MissionCore` 对象何时销毁？请说明这期间的所有权变化。

### 面试参考回答

`owner` 在这一行通过 `std::unique_ptr` 的移动构造接管原来由 `core_` 管理的对象。移动完成后 `core_` 仍然是一个可用的智能指针变量，内部存的指针是空的。`MissionCore` 原对象仍活在原来的地址，由 `owner` 管理。

函数返回时，局部变量 `owner` 被析构。因为它仍持有原对象，默认删除器会销毁这个 `MissionCore` 并释放内存。后续如果服务回调继续执行 `core_->find()`，此时 `core_` 为空，通过它访问对象会导致未定义行为。

### 核心知识点

`std::move` 使表达式可以匹配移动构造。转移所有权由 `unique_ptr` 的移动构造完成。被管理对象在该过程保持原地址，随后由新所有者析构时调用的删除器负责释放。相同的规则也解释了为什么局部唯一所有者通过 RAII 管理对象寿命。

### 项目中的应用

项目通过 `std::make_unique` 创建由节点成员 `core_` 持有的任务核心，查询会通过该成员访问对象。本题的所有权转移为假设代码，当前查询回调直接借用任务核心。[创建任务核心](../../src/amr_mission/src/mission_node.cpp#L110) · [查询访问](../../src/amr_mission/src/mission_node.cpp#L163) · [成员声明](../../src/amr_mission/src/mission_node.cpp#L619)

### 常见错误

- 认为智能指针移动会移动或销毁被管理对象。
- 认为局部 `owner` 析构后原对象仍由 `core_` 持有。
- 混淆源智能指针对象仍存在与源指针仍可解引用。

[完整原始面试记录](../sessions/2026-12-10.md#q047)
