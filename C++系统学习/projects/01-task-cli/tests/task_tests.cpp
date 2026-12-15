#include "task_store.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

void check(bool ok, const std::string& reason) {
    if (!ok) throw std::logic_error{"test failed: " + reason};
}

void testCommands() {
    TaskStore store;
    check(execute(store, "add   ") == "error: empty title\n", "empty title");
    check(execute(store, "add   Learn C++  ") == "added 1\n", "first ID");
    for (const auto* bad : {"done", "done -1", "done 0", "done 1abc",
                            "done 1 2", "done 9999999999999999"}) {
        check(execute(store, bad) == "error: expected one positive ID\n", bad);
    }
    check(execute(store, "list") == "1 [ ] Learn C++\n", "bad input changed state");
    check(execute(store, "done 2") == "error: not found\n", "missing ID");
    check(execute(store, "done 1") == "OK\n", "complete");
    check(execute(store, "list") == "1 [x] Learn C++\n", "completion flag");
    check(execute(store, "remove 1") == "OK\n", "remove");
    check(execute(store, "list") == "(empty)\n", "empty list");
}

void testFiles(const fs::path& dir) {
    const auto file = dir / "tasks.txt";
    TaskStore store;
    execute(store, R"(add Learn "C++" \ today)", file);
    execute(store, "done 1", file);
    execute(store, "add temporary", file);
    execute(store, "remove 2", file);
    auto loaded = TaskStore::load(file);
    const std::string expected = "1 [x] Learn \"C++\" \\ today\n";
    check(execute(loaded, "list") == expected, "round trip");
    check(execute(loaded, "add new") == "added 3\n", "reused deleted ID");

    const auto busy = dir / "tasks.txt.saving";
    fs::create_directory(busy);
    try {
        execute(store, "remove 1", file);
        check(false, "busy save succeeded");
    } catch (const std::runtime_error& e) {
        check(std::string{e.what()} == "save in progress", "unexpected error");
    }
    fs::remove(busy);
    check(execute(store, "list") == expected, "lost memory state");
    auto old = TaskStore::load(file);
    check(execute(old, "list") == expected, "lost disk state");

    for (const auto& target : {dir / "missing" / "file", dir / "directory"}) {
        if (target.filename() == "directory") fs::create_directory(target);
        try {
            store.save(target);
            check(false, "bad destination accepted");
        } catch (const fs::filesystem_error&) {
            check(!fs::exists(target.string() + ".saving"), "left scratch directory");
        }
    }

    for (const auto* bad : {"", "tasks-v1 1\n1 0 \"bad ID\"\n",
                            "tasks-v1 2\n1 2 \"wrong flag\"\n",
                            "tasks-v1 2\n1 0\"missing space\"\n",
                            "tasks-v1 2\n1 0 \"unfinished\n",
                            "tasks-v1 2\n1 0 \"x\" extra\n",
                            "tasks-v1 2\n1 0 \"x\"\n1 0 \"y\"\n"}) {
        std::ofstream{file} << bad;
        try {
            TaskStore::load(file);
            check(false, "bad data accepted");
        } catch (const std::runtime_error& error) {
            const std::string message{error.what()};
            check(message.starts_with(file.string() + ":"), "missing file name");
            check(message.ends_with(": invalid task header") ||
                  message.ends_with(": invalid task row"), "unexpected data error");
        }
    }
    std::ofstream{file} << "tasks-v1 3\n1 0 \"ok\"\n2 0 \"private title\n";
    try {
        TaskStore::load(file);
        check(false, "incomplete row accepted");
    } catch (const std::runtime_error& error) {
        check(error.what() == file.string() + ":3: invalid task row", "row diagnostic");
    }
}

int main() {
    const auto dir = fs::temp_directory_path() /
        ("cpp-tests-" + std::to_string(std::random_device{}()));
    try {
        testCommands();
        if (!fs::create_directory(dir)) throw std::runtime_error{"directory exists"};
        testFiles(dir);
        fs::remove_all(dir);
        std::cout << "commands and files OK\n";
    } catch (const std::exception& error) {
        std::cerr << dir << ": " << error.what() << '\n';
        return 1;
    }
}
