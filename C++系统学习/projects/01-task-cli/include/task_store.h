#pragma once

#include <filesystem>
#include <string>
#include <vector>

struct Task {
    int id;
    bool done;
    std::string title;
};

class TaskStore {
public:
    int add(std::string title);
    bool complete(int id);
    bool remove(int id);
    const std::vector<Task>& tasks() const { return tasks_; }

    void save(const std::filesystem::path& file) const;
    static TaskStore load(const std::filesystem::path& file);

private:
    std::vector<Task> tasks_;
    int nextId_ = 1;
};

// file 为空时，只在内存中操作。
std::string execute(TaskStore& store, const std::string& line,
                    const std::filesystem::path& file = {});
