# 22 · filesystem 与可靠写入

[返回学习地图](../README.md) · [上一篇](21-文本与二进制文件.md) · [下一篇](23-配置JSON与序列化.md)

**保存任务时新文件只写了一半就失败，原来的任务还能找回来吗？** 先写临时文件，确认成功后替换旧文件。内存里的修改也等保存成功后再生效。

## 为什么内存也要等

如果先把 1 号任务从列表里删除，再发现磁盘不可写，用户现在看到的列表和重启后就不一样了。在 [command.cpp](../projects/01-task-cli/src/command.cpp) 里追踪 `candidate`，它是一份独立的候选列表。

```text
原列表 → 复制一份 → 在副本上修改 → 写临时文件 → 关闭并检查 → 替换磁盘文件 → 接受副本
                                        └─ 保存出错时向上报告，保留原列表
```

小任务列表复制一次容易理解。列表很大时，复制和全量重写都可能昂贵，可以再考虑[数据库事务](53-数据库访问.md)。

## 在文件系统中走一遍

Debug **file_tasks**。在 [task_file.cpp](../projects/01-task-cli/src/task_file.cpp) 的 `fs::rename(temp, file);` 打断点。第二次暂停时，原文件还是未完成，新文件已写成完成。Step Over 后，原路径读到的是新内容。

- `fs` 是 `std::filesystem` 的短名字。`path / "new.txt"` 把目录和文件名组合成路径。
- `create_directory` 创建相邻的 `tasks.txt.saving` 临时目录。已存在就拒绝本次保存，避免复用别人留下的文件。
- `rename` 在当前 macOS 示例中把同一文件系统上的临时文件替换到目标路径。`remove` 负责清理临时文件或空目录。

## 故意让保存失败

Debug **task_tests**，在 [testFiles](../projects/01-task-cli/tests/task_tests.cpp) 中找到 `execute(store, "remove 1", file);`。测试已经占用了临时目录。继续执行会进入 `catch`，随后两次核对列表，分别检查内存和磁盘都保留 1 号任务。

这套做法面向单进程练习，无法解决多个进程同时更新、断电持久性或进程崩溃后残留目录的问题。若出现 `save in progress`，先确认没有程序正在写入，再检查和备份临时目录内容。
