# 32 · future、promise 与一次性异步结果

[返回学习地图](../README.md) · [上一篇](31-条件变量与任务队列.md) · [下一篇](33-atomic与内存模型.md)

**两个目录分开统计，主线程怎样拿到结果，子任务出错又由谁处理？** 用 `future` 保存一次异步工作的结果。调用 `get()` 时，结果就绪会返回值，任务抛出的异常也会在这里出现。

## 先看两批输入

运行 **file_index**，打开 [32_index.cpp](../examples/32_index.cpp)。为了专注并发，演示直接给出文件名，没有扫描本机磁盘。第一批有 `a.cpp`、`a.h`，第二批有 `b.cpp`、`readme.md`。

```cpp
auto a = scan({"a.cpp", "a.h"});
auto b = scan({"b.cpp", "readme.md"});
Counts total = a.get();
for (const auto& [ext, count] : b.get()) total[ext] += count;
```

`scan` 用 `std::async(std::launch::async, ...)` 启动工作，每批建立自己的表。先启动两批，再取结果，主线程负责合并。输出 `processed: 4` 和 `.cpp: 2`。这和 Java 的 `Future.get()` 都可能等待结果，C++ 的普通 `future` 通常只能取一次。

## 失败结果走哪条路

第三次传入空路径。`countFiles` 抛出 `invalid_argument`，在 `invalid.get()` 外面捕获，输出 `failed: empty path`。如果把断点放在 `throw` 和 `catch`，会看到两处运行在不同线程。

`std::promise<T>` 可在回调里手动用 `set_value` 或 `set_exception` 交付结果，`get_future()` 留给接收方。`packaged_task` 则把一个可调用对象和结果绑在一起。只想检查现在好了没有，可以调用 `wait_for`，等待超时不会自动取消任务。

## 自己增加一条输入

在第二批加入 `"c.cpp"`，总数应为 5，cpp 数应为 3，最后的错误提示保持不变。下一篇看两个任务为什么能共用一个进度数字。
