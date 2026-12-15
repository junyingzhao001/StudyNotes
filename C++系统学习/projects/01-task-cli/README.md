# 项目一 · 在 CLion 做一个能保存的任务管理器

**目标是从一条键盘输入，跟到文件写入，再重启验证数据。** 这个小项目已经可以运行。打开 [C++ 系统学习根目录](../../README.md)，选 **task_cli**。第一次无需配置，也不会在工作目录写文件。

## 第一轮，观察程序自动演示

直接点 Run。它会添加两项任务、完成第一项、拒绝 `done 2abc` 和 `done 9`、打印列表、删除第一项、再次打印。最后应该只剩 `2 [ ] Write tests`。删除第一项并不会把第二项改成 1 号。

## 第二轮，自己输入命令

选择 **task_cli** 的 **CMake Application** 运行配置，打开 **Run → Edit Configurations**。在 **Program arguments** 填入 `--interactive`，运行后点击控制台，逐行输入以下内容。

```text
add 读 C++
add 写测试
done 1abc
done 1
list
remove 2
list
quit
```

`done 1abc` 应显示 `error: expected one positive ID`。第一次列出两项，第二次只剩 `1 [x] 读 C++`。这个模式退出后清空，适合反复试错。输入 `quit` 或结束输入即可退出。

## 第三轮，关闭再打开

1. 把运行参数换成 `--file "my tasks.txt"`，在 **Working directory** 中指定一个你自己的、已存在的练习目录。第一次请选一个没被占用的新文件名。后续保存会替换这个任务文件。
2. 运行，第一行 `data` 显示真正使用的绝对路径。输入 `add 读 C++`、`done 1`、`quit`，每条命令按一次回车。每次成功修改都会立即保存。
3. 保持参数和目录不变，再运行，输入 `list`。应看到 `1 [x] 读 C++`。用 CLion 打开刚才的文本文件，对照[第 21 篇](../../docs/21-文本与二进制文件.md)读懂每一列。
4. 清空 Program arguments 即可回到自动演示。若想保留不同模式，可复制运行配置并分别命名。

运行参数、工作目录和 CMake 参数是三个不同设置。可查 JetBrains 的[运行配置说明](https://www.jetbrains.com/help/clion/run-debug-configuration-application.html)。文件模式按单进程设计，请勿同时启动两个实例修改同一份数据。已存在的空文件、坏格式文件都会被拒绝，父目录缺失时保存会失败。

## 一条 done 命令经过哪里

| 想弄明白的事 | 打开文件并在这里暂停 |
| --- | --- |
| 参数和一整行输入从哪儿来 | [main.cpp](src/main.cpp) 的 `std::getline` |
| 为什么 `1abc` 被拒绝 | [command.cpp](src/command.cpp) 的 `readId` |
| 哪一行改了状态 | [task_store.cpp](src/task_store.cpp) 的 `it->done = true;` |
| 保存失败为何不会误报成功 | [task_file.cpp](src/task_file.cpp) 的 `fs::rename`，再看 `execute` 最后的 `store = std::move(candidate);` |
| 怎样自动确认数据没丢 | 运行 **task_tests**，读 [task_tests.cpp](tests/task_tests.cpp) 的 `testFiles` |

## 轮到你加功能

给程序加 `pending` 命令，只展示未完成任务。先在 `testCommands` 中添加任务 A、B，完成 A，检查新命令只返回 `2 [ ] B`。让测试先失败，再改 `list` 的过滤逻辑与命令分支。最后确认原来的 `list` 依然显示两条，所有任务完成后 `pending` 返回 `(empty)`。

过滤后是否为空，要看实际输出条数。原列表非空也可能没有待办。
