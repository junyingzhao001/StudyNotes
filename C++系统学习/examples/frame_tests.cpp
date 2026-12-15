#include "frame.h"
#include <iostream>

int main() {
    const std::string binary{"a\0b", 3};
    const auto bytes = encodeFrame("") + encodeFrame(binary) + encodeFrame("你好");
    if (encodeSize(0x01020304) != "\x01\x02\x03\x04") return 1;
    for (std::size_t cut = 0; cut <= bytes.size(); ++cut) {
        FrameParser parser;
        auto result = parser.push(bytes.substr(0, cut));
        const auto tail = parser.push(bytes.substr(cut));
        result.insert(result.end(), tail.begin(), tail.end());
        if (result != std::vector<std::string>{"", binary, "你好"} || parser.incomplete()) {
            std::cerr << "split failed at " << cut << '\n';
            return 1;
        }
    }
    FrameParser partial;
    if (!partial.push(encodeSize(5) + "he").empty() || !partial.incomplete()) return 1;
    const std::string large(maxBody, 'x');
    FrameParser boundary;
    if (boundary.push(encodeFrame(large)) != std::vector<std::string>{large}) return 1;
    try {
        boundary.push(encodeSize(maxBody + 1));
        return 1;
    } catch (const std::length_error&) {
        std::cout << "splits and limits OK\n";
    }
}
