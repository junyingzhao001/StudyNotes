# 18 · 算法、迭代器、Lambda 与 ranges

[返回学习地图](../README.md) · [上一篇](17-关联容器与适配器.md) · [下一篇](19-错误模型.md)

**首页要显示下一条待办和未完成总数。** 可以把“什么算待办”写一次，查找和统计都用这条规则，避免两处统计口径不同。

## 顺序决定“下一条”是哪条

运行 **todo**，在 [18_todo.cpp](../examples/18_todo.cpp) 里看初始列表。3 号 Ship 未完成，1 号 Build 已完成，2 号 Test 未完成。按编号从小到大处理，首页应显示 `next: Test` 和 `pending: 2`。

```cpp
std::ranges::sort(tasks, {}, &Task::id);
auto pending = [](const Task& task) { return !task.done; };
auto first = std::ranges::find_if(tasks, pending);
```

- `sort` 原地排序。`{}` 选默认升序，`&Task::id` 告诉它拿每项的编号作比较。想保留原顺序时先复制一份。
- `pending` 是一个返回布尔值的小函数，类似 Java 的 `Predicate<Task>`。
- `find_if` 像 `stream().filter(...).findFirst()`。C++ 返回指向元素位置的迭代器。它等于 `tasks.end()` 时代表没找到，不能再写 `first->title`。
- `count_if(tasks, pending)` 统计满足同一条件的项数。`ranges` 版本能直接接收容器，传统算法常要传 `begin()` 和 `end()`。

## 验证两个边界

暂时注释排序语句，下一条变成 Ship，数量仍为 2。恢复排序，把所有任务改成已完成。应只输出 `pending: 0`。如果你还希望看到 `next: none`，给现有 `if` 增加一个 `else` 分支。
