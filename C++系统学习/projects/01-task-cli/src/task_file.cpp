#include "task_store.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace fs = std::filesystem;

void TaskStore::save(const fs::path& file) const {
    // 单进程教学用。使用同一目录中的独立子目录，避免覆盖已有临时文件。
    auto scratch = file;
    scratch += ".saving";
    if (!fs::create_directory(scratch)) throw std::runtime_error{"save in progress"};
    const auto temp = scratch / "new.txt";
    try {
        std::ofstream out{temp};
        if (!out) throw std::runtime_error{"cannot open temporary file"};
        out << "tasks-v1 " << nextId_ << '\n';
        for (const auto& task : tasks_) {
            out << task.id << ' ' << task.done << ' ' << std::quoted(task.title) << '\n';
        }
        out.close();
        if (!out) throw std::runtime_error{"write failed"};
        fs::rename(temp, file);
    } catch (...) {
        std::error_code ignored;
        fs::remove(temp, ignored);
        fs::remove(scratch, ignored);
        throw;
    }
    std::error_code ignored;
    fs::remove(scratch, ignored);
}

namespace {
// 只接受 “编号 0或1 带引号标题”。字段分隔符必须存在。
bool parseRow(const std::string& line, Task& task) {
    std::istringstream row{line};
    std::string status, extra;
    if (!(row >> task.id) || (row.peek() != ' ' && row.peek() != '\t')) return false;
    if (!(row >> status) || (status != "0" && status != "1")) return false;
    task.done = status == "1";
    row >> std::ws;
    if (row.peek() != '"' || !(row >> std::quoted(task.title)) || (row >> extra))
        return false;
    return task.title.find_first_not_of(" \t\r\n\f\v") != std::string::npos
        && task.title.find('\r') == std::string::npos;
}
}

TaskStore TaskStore::load(const fs::path& file) {
    std::ifstream in{file};
    if (!in) throw std::runtime_error{"cannot open " + file.string()};
    std::string line, version, extra;
    std::getline(in, line);
    std::istringstream header{line};
    TaskStore store;
    if (!(header >> version >> store.nextId_) || version != "tasks-v1"
        || store.nextId_ <= 0 || (header >> extra))
        throw std::runtime_error{file.string() + ":1: invalid task header"};

    int previous = 0;
    std::size_t lineNumber = 1;
    while (std::getline(in, line)) {
        ++lineNumber;
        Task task{};
        if (!parseRow(line, task) || task.id <= previous || task.id >= store.nextId_)
            throw std::runtime_error{file.string() + ":" + std::to_string(lineNumber)
                                     + ": invalid task row"};
        previous = task.id;
        store.tasks_.push_back(task);
    }
    if (in.bad() || !in.eof()) throw std::runtime_error{"read failed: " + file.string()};
    return store;
}
