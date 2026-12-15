# 按场景选 Demo

在 CLion 打开[课程根目录](../README.md)，从运行配置里按第一列选目标。点第一列的链接可以看入口源码，第二列是对应文章。多个章节会从不同角度使用同一个程序，默认均无须填写参数。

| 目标和源码 | 章节 | 运行时重点看什么 |
| --- | --- | --- |
| [`hello`](00_hello.cpp) | [00](../docs/00-环境与学习方式.md) | 换名字、改退出码，验证确实运行了自己改的代码 |
| [`score`](score/main.cpp) | [01](../docs/01-源码如何变成程序.md)、[05](../docs/05-作用域头文件与cpp.md) | 调用另一个 cpp 的函数，把 120 限制到 100 |
| [`score_trace`](score/score.cpp) | [06](../docs/06-宏与条件编译.md) | 同一份源码多出一行 raw，比较编译开关 |
| [`progress`](02_progress.cpp) | [02](../docs/02-类型初始化与表达式.md) | 完成 2/3，为什么会显示 0% |
| [`order`](03_order.cpp) | [03](../docs/03-控制流与数据建模.md) | 第一次能取消，再点一次会拒绝 |
| [`title`](04_title.cpp) | [04](../docs/04-函数重载引用与Lambda.md) | 预览加急不改原文，确认才改 |
| [`account`](08_account.cpp) | [08](../docs/08-类与封装.md)、[27](../docs/27-调试器与Sanitizer.md) | 拒绝负数和超额扣款，允许正好取完 |
| [`class_lifecycle`](class_lifecycle.cpp) | [09](../docs/09-构造析构与对象生命周期.md) | 先开数据库再开文件，模拟逆序关闭 |
| [`upload`](11_upload.cpp) | [11](../docs/11-拷贝移动与特殊成员.md)、[12](../docs/12-智能指针与所有权.md) | 原图交给上传任务，关掉的页面跳过更新 |
| [`notification`](13_notification.cpp) | [13](../docs/13-继承与运行时多态.md) | 把同一条提醒换成控制台输出和内存收件箱 |
| [`stock`](14_stock.cpp) | [14](../docs/14-模板与concepts.md) | 整箱和散装重量共用一个显示规则 |
| [`command_view`](15_command.cpp) | [15](../docs/15-string-view与span.md)、[46](../docs/46-Unicode与编码.md) | 读出标题，保留原始命令，查看 UTF-8 字节数 |
| [`tasks`](16_tasks.cpp) | [07](../docs/07-指针引用与生命周期.md)、[16](../docs/16-顺序容器.md) | 改完副本后，原任务为何仍没勾选 |
| [`counts`](17_counts.cpp) | [17](../docs/17-关联容器与适配器.md) | 查询不存在的标签，键数从 2 变到 3 |
| [`todo`](18_todo.cpp) | [18](../docs/18-算法迭代器与ranges.md) | 排序和筛选，找到下一项 Test，还剩 2 项 |
| [`task_cli`](../projects/01-task-cli/src/main.cpp) | [19](../docs/19-错误模型.md)、[20](../docs/20-流与格式化.md)、[25](../docs/25-CMake与项目结构.md)、[28](../docs/28-依赖日志与配置组织.md)、[52](../docs/52-系统与进程接口.md) | 自动演示、键盘输入或文件保存，见[操作步骤](../projects/01-task-cli/README.md) |
| [`file_tasks`](file_tasks.cpp) | [10](../docs/10-RAII资源管理.md)、[21](../docs/21-文本与二进制文件.md)、[22](../docs/22-filesystem与可靠写入.md) | 真实文件保存两次，读回带双引号的标题 |
| [`task_tests`](../projects/01-task-cli/tests/task_tests.cpp) | [26](../docs/26-测试与可测试设计.md)、[49](../docs/49-代码质量与持续集成.md) | 故意占用临时目录，确认失败时旧数据仍在 |
| [`stop_export`](29_stop.cpp) | [29](../docs/29-thread与jthread.md)、[50](../docs/50-额外同步工具.md) | 第一页后取消，最终只导出 1/3 |
| [`tickets`](30_tickets.cpp) | [30](../docs/30-mutex与锁范围.md) | 两人抢一张票，合计只卖出 1 张 |
| [`thread_queue`](thread_queue.cpp) | [31](../docs/31-条件变量与任务队列.md)、[34](../docs/34-任务执行器与线程池.md) | 打印三份文件，队满和关闭后各拒绝一次 |
| [`file_index`](32_index.cpp) | [32](../docs/32-future与promise.md)、[33](../docs/33-atomic与内存模型.md) | 两批固定文件名合并计数，捕获空路径异常 |
| [`frame_parser`](frame_parser.cpp) | [35](../docs/35-网络基础.md)、[38](../docs/38-消息边界超时与背压.md)、[42](../docs/42-鲁棒性与安全边界.md)、[47](../docs/47-二进制数据与字节序.md) | 分三次接收两条消息，再拒绝超长包头 |
| [`tcp_local`](37_tcp.cpp) | [24](../docs/24-C接口ABI与回调.md)、[37](../docs/37-TCP客户端与服务端.md) | 仅本机 TCP，发 ping 收 pong，适用 macOS、Linux |
| [`frame_tests`](frame_tests.cpp) | [40](../docs/40-网络测试与可靠性.md) | 22 种切分方式，逐一核对空消息、二进制和中文 |
| [`capacity`](41_capacity.cpp) | [41](../docs/41-性能分析与内存成本.md) | 实测插入 1,000 项期间容量改变的次数 |

## 怎么开始改

先点 Run 看基准结果，再按文章提示打断点。修改一项输入或条件，自己先猜结果，最后重新运行验证。想保留自己的版本，可以按[第 25 篇](../docs/25-CMake与项目结构.md)创建新目标。

## 命令行也能验证

在课程根目录运行 `bash scripts/run_examples.sh`。脚本优先使用 PATH 中的 CMake，在 macOS 也会尝试从默认安装位置寻找 CLion 的 CMake 和 Ninja。`SANITIZE=1 bash scripts/run_examples.sh` 会额外启用 ASan 和 UBSan。使用支持这些选项的编译器和标准库。

如果 cmake 和 ctest 已加入 PATH，也可以手动执行下面的命令。这里用单配置构建器演示。

```bash
cmake -S . -B build/manual -DCMAKE_BUILD_TYPE=Debug
cmake --build build/manual --parallel 4
ctest --test-dir build/manual --output-on-failure
```

只验证一个目标可以在最后一行加 `-R '^account$'`。环境禁止监听本机端口时可加 `-E '^tcp_local$'`，这种情况下还需要在允许回环通信的环境中单独验证真实 TCP。
