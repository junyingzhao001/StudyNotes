#include "task_store.h"
#include <filesystem>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

int main() {
    const auto folder = fs::temp_directory_path() /
        ("cpp-tasks-" + std::to_string(std::random_device{}()));
    try {
        if (!fs::create_directory(folder)) throw std::runtime_error{"directory exists"};
        const auto file = folder / "tasks.txt";
        TaskStore tasks;
        tasks.add("Learn \"C++\"");
        tasks.save(file);
        tasks.complete(1);
        tasks.save(file);
        auto restored = TaskStore::load(file);
        std::cout << execute(restored, "list");
        fs::remove(file);
        fs::remove(folder);
    } catch (const std::exception& error) {
        std::cerr << folder << ": " << error.what() << '\n';
        return 1;
    }
}
