#include <cstddef>
#include <iostream>
#include <vector>

std::size_t growths(std::size_t count, bool preallocate) {
    std::vector<int> ids;
    if (preallocate) ids.reserve(count);
    std::size_t changes = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const auto before = ids.capacity();
        ids.push_back(static_cast<int>(i));
        if (before != ids.capacity()) ++changes;
    }
    return changes;
}

int main() {
    const auto normal = growths(1000, false);
    const auto reserved = growths(1000, true);
    std::cout << "growths during push_back: " << normal << '\n';
    std::cout << "with reserve: " << reserved << '\n';
    return reserved == 0 ? 0 : 1;
}
