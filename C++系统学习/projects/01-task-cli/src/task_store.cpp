#include "task_store.h"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <utility>

int TaskStore::add(std::string title) {
    const auto first = title.find_first_not_of(" \t\r\n\f\v");
    if (first == std::string::npos) throw std::invalid_argument{"empty title"};
    const auto last = title.find_last_not_of(" \t\r\n\f\v");
    title = title.substr(first, last - first + 1);
    if (title.find_first_of("\r\n") != std::string::npos)
        throw std::invalid_argument{"multiline title"};
    if (nextId_ == std::numeric_limits<int>::max())
        throw std::overflow_error{"no IDs left"};
    tasks_.push_back({nextId_, false, std::move(title)});
    return nextId_++;
}

bool TaskStore::complete(int id) {
    auto it = std::ranges::find(tasks_, id, &Task::id);
    if (it == tasks_.end()) return false;
    it->done = true;
    return true;
}

bool TaskStore::remove(int id) {
    return std::erase_if(tasks_, [id](const Task& t) { return t.id == id; }) != 0;
}
