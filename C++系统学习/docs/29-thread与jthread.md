# 29 · thread、jthread 与线程生命周期

[返回学习地图](../README.md) · [上一篇](28-依赖日志与配置组织.md) · [下一篇](30-mutex与锁范围.md)

**用户点了取消，后台导出不能把剩下三页全做完，也不能让线程带着局部变量的地址跑出函数。** 用 `std::jthread` 传递停止请求，在每页开始前检查，再等待线程退出。

## 先让取消时机可重复

运行 **stop_export**，打开 [29_stop.cpp](../examples/29_stop.cpp)。总共三页，固定在第一页结束后发出取消，输出 `exported: 1/3`。没有用 `sleep` 猜线程进度。

```text
导出线程    完成第 1 页 → 发出 firstPage 信号 → 等 resume → 检查停止请求 → 退出
主线程                   收到 firstPage      → 请求停止并放行          → join 返回
```

`binary_semaphore` 可以看成只有一张通行证的闸门。`release()` 放一张票，`acquire()` 等到拿到票再继续。这里用两个闸门只为控制练习时序，实际导出通常在每个可中断的小步骤检查取消。

## 三个容易混淆的操作

- `worker.request_stop()` 记录有人希望停止，正在做的工作不会被强制打断。
- `stop.stop_requested()` 由工作线程主动查看，它可以选一个不破坏数据的时机退出。
- `worker.join()` 让主线程等到工作线程结束。这之后再读 `exported`，不会和工作线程的写入冲突。

普通 `std::thread` 还可 join 时销毁会终止程序。C++20 的 `jthread` 析构时会请求停止并等待，但如果线程卡在不会响应取消的等待里，析构也会卡住。示例里的 `resume.release()` 仍然必要。

## 动手验证

只注释 `worker.request_stop();`，保留放行和 `join`。预期变成 `exported: 3/3`。恢复后，在 `if (stop.stop_requested())` 设断点，第二次命中时对应第 2 页。
