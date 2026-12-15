#include "task_store.h"
#include <optional>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
std::optional<int> readId(std::istream& input) {
    int id{};
    char extra{};
    if (!(input >> id) || id <= 0 || (input >> extra)) return std::nullopt;
    return id;
}

std::string list(const TaskStore& store) {
    std::ostringstream result;
    for (const auto& task : store.tasks()) {
        result << task.id << (task.done ? " [x] " : " [ ] ") << task.title << '\n';
    }
    return store.tasks().empty() ? "(empty)\n" : result.str();
}
}

std::string execute(TaskStore& store, const std::string& line,
                    const std::filesystem::path& file) {
    std::istringstream input{line};
    std::string command;
    input >> command;
    if (command == "list") {
        std::string extra;
        if (input >> extra) return "error: list takes no arguments\n";
        return list(store);
    }

    TaskStore candidate = store;
    std::string reply;
    if (command == "add") {
        std::string title;
        std::getline(input, title);
        try {
            reply = "added " + std::to_string(candidate.add(title)) + "\n";
        } catch (const std::invalid_argument& error) {
            return std::string{"error: "} + error.what() + "\n";
        }
    } else if (command == "done" || command == "remove") {
        const auto id = readId(input);
        if (!id) return "error: expected one positive ID\n";
        const bool found = command == "done" ? candidate.complete(*id)
                                              : candidate.remove(*id);
        if (!found) return "error: not found\n";
        reply = "OK\n";
    } else {
        return "error: unknown command\n";
    }

    // 文件保存失败会在这里抛出异常，原来的 store 仍然完整。
    if (!file.empty()) candidate.save(file);
    store = std::move(candidate);
    return reply;
}
