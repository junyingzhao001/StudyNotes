# 04 · 函数、重载、引用与 Lambda

[返回学习地图](../README.md) · [上一篇](03-控制流与数据建模.md) · [下一篇](05-作用域头文件与cpp.md)

**“预览加急标记”和“确认加急”共用同一个函数，为什么只有确认才应该改原来的标题？** 你需要决定函数拿到的是副本、可修改的原值，还是只读的原值。

## 先看两种函数参数

在 [04_title.cpp](../examples/04_title.cpp) 里，`markUrgent(std::string& title)` 能修改传入的字符串。`print(const std::string& title)` 只读它，省去复制，也不允许通过这个参数改标题。按值写成 `std::string title` 时，传入普通字符串变量会生成独立副本。

Java 里给方法参数重新赋一个 String，不会改掉调用者变量。这里通过 `std::string&` 赋值，调用者能直接看到新内容。

## 为什么预览能放心调用同一个修改函数

```cpp
auto preview = [task]() mutable {
    markUrgent(task);
    print(task);
};
```

把 Lambda 看成一个可以保存起来、稍后调用的小函数。`[task]` 在创建时复制标题，`mutable` 允许它修改这份副本。`auto` 让编译器推断变量类型。执行 `preview()` 后，外面的 `task` 还是原来的值。

运行 **title**，三行依次是 `[!] Review PR`、`Review PR`、`[!] Review PR`。第三行来自直接调用 `markUrgent(task)`。

## 函数重载与这次练习的关系

同名函数可以接收不同参数，例如 `print(int)` 输出编号，`print(const std::string&)` 输出标题。编译器看传入参数来选择，单独改变返回类型无法区分它们。

## 改一个符号验证

把 `[task]` 换成 `[&task]`，让预览直接改原值。第二行也有标记，第三行会出现两次标记。若把 Lambda 存起来留到函数返回后调用，借用的局部变量可能已经销毁。
