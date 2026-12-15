# 05 · 作用域、namespace、头文件与 cpp

[返回学习地图](../README.md) · [上一篇](04-函数重载引用与Lambda.md) · [下一篇](06-宏与条件编译.md)

**两个页面都要把成绩限制在 0～100，规则改了只想改一个地方。** 把“怎么调用”放进头文件，具体计算放进 cpp，两个页面就能共用同一份实现。

## 打开三个文件，沿着调用走一圈

运行 **score**，在 [main.cpp](../examples/score/main.cpp) 的 `grades::normalize(120)` 处打断点，点 **Step Into** 进入函数。最后会输出 `score: 100`。

| 文件 | 它负责回答的问题 |
| --- | --- |
| [score.h](../examples/score/score.h) | 叫什么，收什么，返回什么？`int normalize(int score);` 末尾只有分号，这叫声明 |
| [score.cpp](../examples/score/score.cpp) | 超过 100 怎么办？带函数体的版本叫定义。它也包含自己的头文件，让编译器能检查两者 |
| [main.cpp](../examples/score/main.cpp) | 谁来用？引入声明，调用函数，打印返回值 |

Java 的 `package` 可以帮你理解 `namespace grades` 的一部分作用。另一个模块也能定义 `audio::normalize`，写上 `grades::` 就能选中成绩模块。C++ 的命名空间可以跨多个文件，也不要求和文件夹同名。

## 花括号管得到哪儿

在 [score.cpp](../examples/score/score.cpp) 中，`result` 是函数里的局部变量。它从声明处开始可见，出了函数体就不能通过这个名字访问。`main` 得到的是返回的整数值。**名字能在哪儿写叫作用域，对象从什么时候存在到什么时候叫生命周期。** 两者有时会不同，见[第 07 篇](07-指针引用与生命周期.md)。

头文件外面的 `#ifndef / #define / #endif` 防止同一个 cpp 多次展开相同内容。它管不到另一个 cpp。把普通的非 inline 函数定义放进被多个 cpp 引用的头文件，可能导致重复定义。模板通常需要让调用处看到定义，会放在头文件里。

## 自己加一条规则

在 `score.h` 的 `grades` 里声明 `bool passed(int score);`，在 `score.cpp` 同一个命名空间里实现 `return normalize(score) >= 60;`。在 `main` 打印 `grades::passed(59)` 和 `grades::passed(60)`，默认分别得到 0 和 1。只写声明就调用，会遇到[第 01 篇](01-源码如何变成程序.md)的链接错误。
