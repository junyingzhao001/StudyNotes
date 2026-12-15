# 10 · RAII 资源管理

[返回学习地图](../README.md) · [上一篇](09-构造析构与对象生命周期.md) · [下一篇](11-拷贝移动与特殊成员.md)

**读任务文件时遇到坏数据，提前返回或抛异常，谁来关文件？** 把文件交给局部对象管理，对象销毁时负责清理。这种做法叫 RAII。

## 从 Java 的 try-with-resources 理解

Java 里可以写 `try (var in = …) { … }`，把关闭动作交给代码块。C++ 的 `std::ifstream in{file};` 自己管理文件。正常返回或因异常退出并展开调用栈时，已经创建好的流对象都会析构，打开的文件随之关闭。

```cpp
std::ifstream in{file};
if (!in) throw std::runtime_error{"cannot open task file"};
```

**构造出一个流对象不保证文件已经打开。** 默认情况下打开失败会设置流的失败状态，所以还要检查 `!in`。

## 为什么写文件又手动 close

运行 **file_tasks**，在 [task_file.cpp](../projects/01-task-cli/src/task_file.cpp) 里找到 `out.close();`。程序写的东西可能还在缓冲区里，关闭时才报告错误。这里必须在替换旧文件前确认写入成功，因此主动关闭并检查 `if (!out)`。遇到更早的异常时仍有析构负责清理资源。

RAII 也适用于[第 30 篇的锁](30-mutex与锁范围.md)。持锁对象离开花括号时解锁。资源释放和业务成功是两件事，关闭文件不能保证保存一定成功。

## 看一次失败路径

在包含 `invalid task header` 的抛出异常语句上打断点，Debug **task_tests**。测试故意读一个空文件。观察调用栈从 `load` 回到测试的 `catch`，继续运行能看到 `commands and files OK`。
