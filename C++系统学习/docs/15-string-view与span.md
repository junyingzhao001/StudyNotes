# 15 · string、string_view 与 span

[返回学习地图](../README.md) · [上一篇](14-模板与concepts.md) · [下一篇](16-顺序容器.md)

**批量导入命令时，想只看 `add` 后面的任务标题，同时保留原始命令。** 可以把字符串想象成一张纸，`string_view` 是盖在纸上的取景框。移动框不会剪掉原文。

## 一次预览三条命令

运行 **command_view**，打开 [15_command.cpp](../examples/15_command.cpp)。`main` 把一组字符串交给 `preview`。中间的 `list` 被跳过，另外两条只显示标题。

```cpp
std::string_view text = line;
if (!text.starts_with("add ")) continue;
text.remove_prefix(4);
```

`starts_with` 先确认前四个字节是 `add `，连空格一起算。`remove_prefix(4)` 把起点向后挪四个字节。直接去掉超过视图长度的前缀会出错，所以检查有必要。

| 类型 | 这里保存什么 | 是否拥有数据 |
| --- | --- | --- |
| `std::string` | 一条完整命令 | 有自己的字符数据 |
| `std::string_view` | 一段字符的起点和长度 | 借用一条命令中的字符 |
| `std::span<const std::string>` | 一串连续字符串对象的起点和数量 | 借用整个数组，只能通过它读取 |

## 读输出，检查两个容易误会的地方

`Learn C++ (9 bytes)`、`你好 (6 bytes)` 说明当前 UTF-8 文本的 `size()` 数的是字节。`original: add Learn C++` 说明第一条命令仍然完整。`string_view` 末尾也未必有 C 字符串需要的 `\0`。

把 `preview(lines)` 改成 `preview(std::span{lines}.first(2))`，中文标题应消失。如果要把预览结果留到原始数组销毁后再用，先用 `std::string{text}` 复制内容。
