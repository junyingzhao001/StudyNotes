#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

inline constexpr std::uint32_t maxBody = 1024 * 1024;

inline std::string encodeSize(std::uint32_t size) {
    std::string header;
    for (int shift : {24, 16, 8, 0}) {
        header.push_back(static_cast<char>((size >> shift) & 0xff));
    }
    return header;
}

inline std::string encodeFrame(std::string_view body) {
    if (body.size() > maxBody) throw std::length_error{"frame too large"};
    return encodeSize(static_cast<std::uint32_t>(body.size())) + std::string(body);
}

class FrameParser {
public:
    std::vector<std::string> push(std::string_view bytes) {
        buffer_ += bytes;
        std::vector<std::string> frames;
        while (buffer_.size() >= 4) {
            const auto size = readSize();
            if (size > maxBody) throw std::length_error{"frame too large"};
            if (buffer_.size() < 4 + size) break;
            frames.push_back(buffer_.substr(4, size));
            buffer_.erase(0, 4 + size);
        }
        return frames;
    }

    bool incomplete() const { return !buffer_.empty(); }

private:
    std::uint32_t readSize() const {
        std::uint32_t value = 0;
        for (int i = 0; i < 4; ++i) {
            value = (value << 8) | static_cast<unsigned char>(buffer_[i]);
        }
        return value;
    }

    std::string buffer_;
};
