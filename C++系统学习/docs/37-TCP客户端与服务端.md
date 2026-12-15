# 37 · TCP 客户端与服务端

[返回学习地图](../README.md) · [上一篇](36-Asio执行模型.md) · [下一篇](38-消息边界超时与背压.md)

**在 CLion 点一次 Run，自己给自己发一次 TCP 请求。** 你会看到连接建立、分多次收取一条消息，以及响应怎样沿着同一条连接返回。无需先启动外部服务。

## 先运行 tcp_local

macOS 和 Linux 下选择 **tcp_local**，打开 [37_tcp.cpp](../examples/37_tcp.cpp)。控制台应出现 `server got: ping` 和 `client got: pong`。程序只监听 `127.0.0.1`，端口填 0 让系统分配。客户端和服务端在同一进程中按顺序执行。

```text
服务端  socket → bind → listen → getsockname → accept → 收 ping → 发 pong
客户端                             connect  ────────→ 发 ping → 收 pong
```

先在 `checked(::connect...` 打断点。此时 `getsockname` 已取到实际地址。`connect` 向已经监听的端口建连，操作系统会暂存待接收连接，随后 `accept` 取到负责本次通信的新 socket。原来的监听 socket 负责接新连接。

## 为什么 ping 需要至少读三次

[第 35 篇](35-网络基础.md)的编码把 4 字节头和 4 字节正文组成 8 字节。`receiveOne` 每次只准备 `char chunk[3]`。即使前两次都读满，也得再读至少一次。每次 `recv` 返回的实际数量都交给同一个 `FrameParser`，拿到完整消息才返回。

`sendMessage` 也用循环，因为 `send` 有可能只接收了部分字节。`Socket` 的析构函数调用 `close`，包括中途抛出异常的情况。

## 改一个数字验证

把 `chunk[3]` 改成 `chunk[1]`，在 `parser.push` 处打断点。第一个方向要送入八次，最终仍得到 ping。把客户端发送内容换成 `"help"`，客户端应收到 `unknown`。

这个小程序用 POSIX 接口，Windows 默认不生成该目标。每个方向只发一个很短的包，收到第一条就返回。持续服务需要把解析器保存在连接里，处理同批所有消息，还需要超时、断线处理和输出队列。
