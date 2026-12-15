# 27 · 调试器、警告与 Sanitizer

[返回学习地图](../README.md) · [上一篇](26-测试与可测试设计.md) · [下一篇](28-依赖日志与配置组织.md)

**账户还有 70 元，正好扣 70 却失败。** 先让测试重现，再让 CLion 在这笔交易发生时停下，你就能看到哪条规则做错了决定。

## 一次完整的断点练习

1. 打开 [08_account.cpp](../examples/08_account.cpp)，把 `amount > balance_` 故意改成 `amount >= balance_`。Run **account** 会显示 `70 rejected, balance=70`。即使程序退出码为 0，CTest 的 `account` 输出检查也会失败。
2. 在 `if (amount <= 0 ...` 那一行设置断点。可右键断点，把条件设为 `amount == 70`，避免前几次扣款反复停下。
3. Debug **account**。在变量窗口看 `amount` 和 `this` 下的 `balance_`，两者都是 70。在调用栈中选择 `main` 可以看这笔钱从哪儿传进来的。
4. 点 Step Over，观察程序走向拒绝分支。把条件还原为 `>`，再次 Debug。这次应该经过减法，最后余额为 0。再执行 CTest 验证。

## 哪些问题该换工具

| 现象 | 优先用什么 |
| --- | --- |
| 拼错类型、变量没用到、返回局部变量地址 | 先读编译器第一条相关警告或错误 |
| 业务结果不对 | 固定输入、测试、断点、单步 |
| 越界、释放后继续使用 | AddressSanitizer，简称 ASan |
| 有符号整数溢出等部分未定义行为 | UndefinedBehaviorSanitizer，简称 UBSan |
| 多线程无同步地冲突访问同一数据 | ThreadSanitizer，简称 TSan，单独构建 |

## 给程序加运行时检查

在 macOS 的 CLion Terminal 进入课程目录执行 `SANITIZE=1 bash scripts/run_examples.sh`。脚本在 `build/verify-asan` 单独构建，启用 ASan 和 UBSan，没有启用 TSan。也可在单独的 CMake Profile 中填写 `-DENABLE_SANITIZERS=ON`，使用支持这些选项的 Clang 或 GCC。

这些工具只检查实际运行到的路径。上面的扣款条件写错时，内存仍完全合法，所以必须保留业务预期。
