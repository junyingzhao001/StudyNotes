# 25 · 项目目录与 CMake target

[返回学习地图](../README.md) · [上一篇](24-C接口ABI与回调.md) · [下一篇](26-测试与可测试设计.md)

**任务程序和测试都要调用同一份业务代码，为什么不会出现两个 main 冲突？** CMake 会按目标分别生成程序。每个程序有自己的入口，公共部分放进一个库。

## 先看这张依赖图

打开[课程工程](../CMakeLists.txt)，找到 `add_subdirectory(projects/01-task-cli)`，再打开[项目一的清单](../projects/01-task-cli/CMakeLists.txt)。CLion 仍然打开课程根目录。

```text
task_cli   (src/main.cpp)            ─┐
task_tests (tests/task_tests.cpp)    ─┼→ task_core (业务、命令、文件)
file_tasks (examples/file_tasks.cpp)  ─┘
```

```cmake
add_library(task_core STATIC src/task_store.cpp src/command.cpp src/task_file.cpp)
target_include_directories(task_core PUBLIC include)
add_executable(task_cli src/main.cpp)
target_link_libraries(task_cli PRIVATE task_core)
```

`STATIC` 把公共实现编成静态库。`PUBLIC include` 让库本身及使用它的程序都能找到 `task_store.h`。`PRIVATE task_core` 说明这个程序需要链接该库，无须再向它的使用者传播这个依赖。单独的头文件只提供声明，不能替代链接实现。

## 在 CLion 新建自己的 Demo

1. 在 `examples` 下新建 `my_tasks.cpp`。如果 CLion 询问是否加入已有程序，先取消自动加入，避免给旧目标添加第二个 main。
2. 写上 `#include "task_store.h"`，下一行写 `int main() { TaskStore s; return s.add("first") == 1 ? 0 : 1; }`。
3. 在**课程根目录**清单末尾加下面两行，重载 CMake，选 **my_tasks** 运行。

```cmake
add_executable(my_tasks examples/my_tasks.cpp)
target_link_libraries(my_tasks PRIVATE task_core)
```

没有任何输出也正常。第一条任务编号是 1，退出码就是 0。把预期改成 2，退出码应变成 1。要让 CTest 也执行它，在这两行后面再加 `add_test(NAME my_tasks COMMAND my_tasks)`。
