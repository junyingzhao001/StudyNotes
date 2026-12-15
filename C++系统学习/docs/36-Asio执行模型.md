# 36 · Asio 执行模型

[返回学习地图](../README.md) · [上一篇](35-网络基础.md) · [下一篇](37-TCP客户端与服务端.md)

**一个连接在等数据，另一个连接还能不能先处理？** 异步程序可以先登记“数据到达时做什么”，让线程去处理其他已经就绪的工作。Asio 负责把就绪的事件交给处理函数。

本篇是扩展阅读，使用第三方库 standalone Asio。课程默认工程没有引入它。想直接看收发过程，可以先运行[同步的 tcp_local](37-TCP客户端与服务端.md)，再回来对照。

## 先用定时器看执行顺序

假定已包含 `<asio.hpp>`、`<chrono>` 和 `<iostream>`。以下片段放在 `main` 内，定时器代替网络等待，便于只观察一次回调。

```cpp
asio::io_context io;
asio::steady_timer timer{io, std::chrono::milliseconds{10}};
timer.async_wait([](const asio::error_code& error) {
    if (!error) std::cout << "expired\n";
});
std::cout << "registered\n";
io.run();
```

`async_wait` 登记完成时要调用的函数，这个函数叫回调。当前示例只有一个线程，先打印 `registered`。`io.run()` 让当前线程进入事件循环，等到定时器完成就调用回调，成功时打印 `expired`。没有其他工作后 `run` 返回。

## 换成网络操作，谁需要活到最后

解析主机名可以用 `tcp::resolver`，连接用 `tcp::socket`，`tcp` 代表 `asio::ip::tcp`。异步读写会引用指定的内存。`asio::buffer` 描述地址和长度，通常不复制实际内容。把局部字符串的地址交给异步写入后立刻离开函数，回调执行前原字符串可能已经销毁。

连接对象可以把缓冲区放在成员里，并确保未完成操作期间连接对象仍然有效。回调要检查错误和实际读写量。多个线程同时运行事件循环时，还要保证同一个连接的状态更新不会互相冲突。

## 验证理解

若删掉唯一的 `io.run()`，这个例子还能打印哪一行？只有 `registered`。即使过去了 10 毫秒，也没有线程在这个 io_context 上分派完成事件。
