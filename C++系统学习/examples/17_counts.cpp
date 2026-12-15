#include <iostream>
#include <string>
#include <unordered_map>

int main() {
    std::unordered_map<std::string, int> counts;
    for (const auto* tag : {"bug", "feature", "bug"}) {
        ++counts[tag]; // 第一次遇见标签时，先插入 0 再加 1
    }
    std::cout << "bug: " << counts.at("bug") << '\n';
    const auto it = counts.find("docs");
    if (it == counts.end()) std::cout << "after find: " << counts.size() << '\n';

    const int value = counts["docs"]; // 故意演示一次有副作用的查询
    std::cout << "docs: " << value << '\n';
    std::cout << "after []: " << counts.size() << '\n';
}
