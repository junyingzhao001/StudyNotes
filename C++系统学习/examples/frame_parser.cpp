#include "frame.h"
#include <iostream>

int main() {
    const auto bytes = encodeFrame("hello") + encodeFrame("bye");
    FrameParser parser;
    const std::string_view stream = bytes;
    for (auto part : {stream.substr(0, 2), stream.substr(2, 4), stream.substr(6)}) {
        const auto frames = parser.push(part);
        std::cout << "+" << part.size() << " bytes -> " << frames.size() << " frames\n";
        for (const auto& body : frames) std::cout << body << '\n';
    }
    if (parser.incomplete()) return 1;
    try {
        parser.push(encodeSize(maxBody + 1));
    } catch (const std::length_error& error) {
        std::cout << error.what() << '\n';
        return 0; // 协议错误，结束这条连接，丢弃解析器
    }
    return 1;
}
