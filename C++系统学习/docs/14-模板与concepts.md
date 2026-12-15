# 14 · 模板、concepts 与编译期多态

[返回学习地图](../README.md) · [上一篇](13-继承与运行时多态.md) · [下一篇](15-string-view与span.md)

**库存页面同时显示整箱数量和散装重量，负数都按 0 展示。** 两份算法完全相同，只差数字类型，可以用一个函数模板。库存原始数据仍保留，方便查清负库存的原因。

## 看编译器替你填了什么

运行 **stock**，打开 [14_stock.cpp](../examples/14_stock.cpp)。传入 `-3` 时 `T` 是 `int`，结果 `boxes: 0`。传入 `2.5` 时 `T` 是 `double`，结果 `kg: 2.5`。

```cpp
template <typename T>
requires (std::signed_integral<T> || std::floating_point<T>)
T clampZero(T value) {
    return value < T{0} ? T{0} : value;
}
```

`template` 引入一个类型参数。`requires` 给参数加条件，两个 concept 分别检查有符号整数和浮点数，满足其中之一即可。`T{0}` 表示同类型的零。`条件 ? a : b` 表示条件为真时选 a，否则选 b。

这里在编译时根据实参类型生成对应版本。上篇的通知渠道则在运行时根据对象选择行为。模板定义通常放在头文件，方便使用它的 cpp 看到完整实现。

## 验证限制

把 `2.5` 改成 `-0.25`，检查结果为 0。再传入 `"2.5"`，编译会报告条件不满足，因为带引号的是文本。模板不会帮你解析字符串，先恢复数字再继续。
