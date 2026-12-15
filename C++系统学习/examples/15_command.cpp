#include <iostream>
#include <span>
#include <string>
#include <string_view>

void preview(std::span<const std::string> lines) {
    for (const auto& line : lines) {
        std::string_view text = line;
        if (!text.starts_with("add ")) continue;
        text.remove_prefix(4);
        std::cout << text << " (" << text.size() << " bytes)\n";
    }
}

int main() {
    const std::string lines[]{"add Learn C++", "list", "add 你好"};
    preview(lines);
    std::cout << "original: " << lines[0] << '\n';
}
