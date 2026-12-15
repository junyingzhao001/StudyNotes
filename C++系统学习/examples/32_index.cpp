#include <atomic>
#include <filesystem>
#include <functional>
#include <future>
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;
using Counts = std::map<std::string, int>;

Counts countFiles(std::vector<fs::path> files, std::atomic<int>& processed) {
    Counts counts;
    for (const auto& path : files) {
        if (path.empty()) throw std::invalid_argument{"empty path"};
        ++counts[path.extension().string()];
        processed.fetch_add(1, std::memory_order_relaxed);
    }
    return counts;
}

int main() {
    // 两个目录的文件名已给定，专注于并发和合并，不读取电脑上的文件。
    std::atomic<int> processed{0};
    auto scan = [&processed](std::vector<fs::path> files) {
        return std::async(std::launch::async, countFiles, std::move(files),
                          std::ref(processed));
    };
    auto a = scan({"a.cpp", "a.h"});
    auto b = scan({"b.cpp", "readme.md"});
    Counts total = a.get();
    for (const auto& [ext, count] : b.get()) total[ext] += count;
    std::cout << "processed: " << processed.load() << '\n';
    std::cout << ".cpp: " << total.at(".cpp") << '\n';

    auto invalid = scan({""});
    try {
        invalid.get();
    } catch (const std::invalid_argument& error) {
        std::cout << "failed: " << error.what() << '\n';
    }
}
