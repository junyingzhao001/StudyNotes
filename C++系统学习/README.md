# C++ 系统学习 · 用 CLion 边做边学

**从给一条任务打勾开始，逐步做出关掉再打开也能记住进度的程序。** 如果你写过 Java，可以直接从下面的“修改第一条任务”入手。头文件、引用、文件保存和线程等知识，用到时再回到章节查。

## 先跑起来

1. CLion → **File → Open**，选择 `StudyNotes/C++系统学习` 这一层。里面有顶层 [CMakeLists.txt](CMakeLists.txt)。使用 CMake 3.20+ 和支持 C++20 的工具链。
2. 等 CMake 加载完，在顶部选 **hello**，点 **Run**。看到 `C++ is ready` 后，换成 **tasks**。找不到目标时看[第 00 篇](docs/00-环境与学习方式.md)。
3. 打开 [16_tasks.cpp](examples/16_tasks.cpp)，在 `copy.done = true;` 左侧点出红点，点 **Debug**，然后 **Step Over**。观察 `copy.done` 已经是 true，`tasks` 的第一项却还是 false。
4. 把 `Task copy` 改成 `Task& copy` 再运行，两边都变成 true。这个 `&` 就是[第 16 篇](docs/16-顺序容器.md)要解释的区别。做完还原，方便运行原有测试。

## 接下来想做什么

| 想动手做的事 | 在 CLion 选择 | 相关讲解 |
| --- | --- | --- |
| 改成绩规则、打开调试日志 | `score` → `score_trace` | [头文件和 cpp 怎么分](docs/05-作用域头文件与cpp.md) · [宏](docs/06-宏与条件编译.md) |
| 给账户扣款、跟踪对象何时释放 | `account` → `class_lifecycle` → `upload` | [类](docs/08-类与封装.md) · [生命周期](docs/09-构造析构与对象生命周期.md) · [所有权](docs/12-智能指针与所有权.md) |
| 修改第一条任务，统计和筛选 | `tasks` → `counts` → `todo` | [ArrayList 对照](docs/16-顺序容器.md) · [HashMap 对照](docs/17-关联容器与适配器.md) · [查找和排序](docs/18-算法迭代器与ranges.md) |
| 写一个可以重启的待办程序 | `task_cli` → `file_tasks` → `task_tests` | [项目一完整操作](projects/01-task-cli/README.md) · [文件格式](docs/21-文本与二进制文件.md) · [失败后保留原数据](docs/22-filesystem与可靠写入.md) |
| 处理取消、抢票和后台排队 | `stop_export` → `tickets` → `thread_queue` → `file_index` | [取消导出](docs/29-thread与jthread.md) · [互斥锁](docs/30-mutex与锁范围.md) · [条件变量](docs/31-条件变量与任务队列.md) · [取回异步结果](docs/32-future与promise.md) |
| 在本机收发消息 | `frame_parser` → `tcp_local` → `frame_tests` | [一条消息拆开到达](docs/35-网络基础.md) · [真正的 TCP 通信](docs/37-TCP客户端与服务端.md) · [网络测试](docs/40-网络测试与可靠性.md) |

[全部 Demo、源码和预期结果](examples/README.md) · [怎样在 CLion 加自己的程序](docs/25-CMake与项目结构.md) · [怎样打断点找错](docs/27-调试器与Sanitizer.md)

## 怎样知道自己会用了

- **入门**。做到第 18 篇，尝试在 [todo](examples/18_todo.cpp) 里处理“全部完成”，用一句话解释为什么访问查找结果前要检查 `end()`。
- **独立改一个项目**。学到第 28 篇，给[本地任务管理器](projects/01-task-cli/README.md)增加 `pending` 命令，先写会失败的测试，再让测试通过。
- **进阶练习**。用第 29～34 篇的知识完成[并发文件索引器](projects/02-file-indexer/README.md)，再结合第 35～43 篇设计[TCP 任务服务](projects/03-tcp-task-service/README.md)。这两个项目提供任务书和起步 Demo，完整实现留作练习。第 44～55 篇按需查阅。

## 运行范围和验证

默认示例都可以无参数运行，不会自动下载第三方库。`tcp_local` 使用 POSIX socket，仅在类 Unix 平台构建，只访问本机。JSON、Asio、TLS、数据库等扩展章节讲设计和局部用法，未集成这些库。

在 CLion 构建全部目标后选 CTest 的 **All Tests**，或在课程目录执行 `bash scripts/run_examples.sh`。改动输出做实验时，对应测试可能按原始预期报错，恢复练习前的代码再验证。详见[第 26 篇](docs/26-测试与可测试设计.md)。

## 章节索引

### 第一阶段：运行与对象模型

- [00 · 环境与学习方式](docs/00-环境与学习方式.md)
- [01 · 源码如何变成程序](docs/01-源码如何变成程序.md)
- [02 · 类型、初始化与表达式](docs/02-类型初始化与表达式.md)
- [03 · 控制流与数据建模](docs/03-控制流与数据建模.md)
- [04 · 函数、重载、引用与 Lambda](docs/04-函数重载引用与Lambda.md)
- [05 · 作用域、namespace、头文件与 cpp](docs/05-作用域头文件与cpp.md)
- [06 · 宏与条件编译](docs/06-宏与条件编译.md)
- [07 · 指针、引用与生命周期](docs/07-指针引用与生命周期.md)

### 第二阶段：类与所有权

- [08 · 类与封装](docs/08-类与封装.md)
- [09 · 构造、析构与对象生命周期](docs/09-构造析构与对象生命周期.md)
- [10 · RAII 资源管理](docs/10-RAII资源管理.md)
- [11 · 拷贝、移动与特殊成员函数](docs/11-拷贝移动与特殊成员.md)
- [12 · 智能指针与所有权](docs/12-智能指针与所有权.md)
- [13 · 继承与运行时多态](docs/13-继承与运行时多态.md)
- [14 · 模板、concepts 与编译期多态](docs/14-模板与concepts.md)

### 第三阶段：标准库与错误处理

- [15 · string、string_view 与 span](docs/15-string-view与span.md)
- [16 · 顺序容器](docs/16-顺序容器.md)
- [17 · 关联容器与容器适配器](docs/17-关联容器与适配器.md)
- [18 · 算法、迭代器、Lambda 与 ranges](docs/18-算法迭代器与ranges.md)
- [19 · 错误模型：返回值、异常、optional 与 variant](docs/19-错误模型.md)

### 第四阶段：文件与系统边界

- [20 · 输入输出流与格式化](docs/20-流与格式化.md)
- [21 · 文本与二进制文件](docs/21-文本与二进制文件.md)
- [22 · filesystem 与可靠写入](docs/22-filesystem与可靠写入.md)
- [23 · 配置、JSON 与序列化边界](docs/23-配置JSON与序列化.md)
- [24 · C API、ABI 与回调](docs/24-C接口ABI与回调.md)

### 第五阶段：工程开发

- [25 · 项目目录与 CMake target](docs/25-CMake与项目结构.md)
- [26 · 测试与可测试设计](docs/26-测试与可测试设计.md)
- [27 · 调试器、警告与 Sanitizer](docs/27-调试器与Sanitizer.md)
- [28 · 依赖、日志与配置组织](docs/28-依赖日志与配置组织.md)

### 第六阶段：并发

- [29 · thread、jthread 与线程生命周期](docs/29-thread与jthread.md)
- [30 · mutex 与锁范围](docs/30-mutex与锁范围.md)
- [31 · condition_variable 与任务队列](docs/31-条件变量与任务队列.md)
- [32 · future、promise 与一次性异步结果](docs/32-future与promise.md)
- [33 · atomic 与内存模型入门](docs/33-atomic与内存模型.md)
- [34 · 任务执行器与线程池](docs/34-任务执行器与线程池.md)

### 第七阶段：网络

- [35 · 网络基础与协议边界](docs/35-网络基础.md)
- [36 · Asio 执行模型](docs/36-Asio执行模型.md)
- [37 · TCP 客户端与服务端](docs/37-TCP客户端与服务端.md)
- [38 · 消息边界、超时、取消与背压](docs/38-消息边界超时与背压.md)
- [39 · UDP、HTTP 与 TLS 的选择](docs/39-UDP-HTTP与TLS.md)
- [40 · 网络服务测试与可靠性](docs/40-网络测试与可靠性.md)

### 第八阶段：性能、安全与综合项目

- [41 · 性能分析与内存成本](docs/41-性能分析与内存成本.md)
- [42 · 鲁棒性与安全边界](docs/42-鲁棒性与安全边界.md)
- [43 · 综合项目：带网络同步的任务服务](docs/43-综合项目网络任务服务.md)

### 第九阶段：补充专题

- [44 · 类接口设计、运算符与异常安全](docs/44-接口设计运算符与异常安全.md)
- [45 · 常用工具库、时间与随机数](docs/45-工具库时间与随机数.md)
- [46 · Unicode、编码与本地化](docs/46-Unicode与编码.md)
- [47 · 二进制数据、位运算与字节序](docs/47-二进制数据与字节序.md)
- [48 · 共享库、ABI 与发布](docs/48-共享库ABI与发布.md)
- [49 · 代码质量与持续集成](docs/49-代码质量与持续集成.md)
- [50 · C++20 额外同步工具](docs/50-额外同步工具.md)
- [51 · 协程与异步网络](docs/51-协程与异步网络.md)
- [52 · 系统与进程接口](docs/52-系统与进程接口.md)
- [53 · 数据库访问](docs/53-数据库访问.md)
- [54 · Modules 与大型构建优化](docs/54-Modules与大型构建.md)
- [55 · 高级泛型、内存与无锁结构地图](docs/55-高级泛型内存与无锁地图.md)
