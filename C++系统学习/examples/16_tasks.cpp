#include <iostream>
#include <string>
#include <vector>

struct Task {
    int id;
    std::string title;
    bool done = false;
};

Task* findTask(std::vector<Task>& tasks, int id) {
    for (auto& task : tasks) {
        if (task.id == id) return &task;
    }
    return nullptr;
}

int main() {
    std::vector<Task> tasks;
    tasks.reserve(2);
    std::cout << "after reserve: " << tasks.size() << '\n';
    tasks.push_back({7, "Learn C++"});
    tasks.push_back({8, "Write tests"});

    Task copy = tasks.at(0);
    copy.done = true;
    std::cout << std::boolalpha << "copy: " << copy.done
              << ", original: " << tasks.at(0).done << '\n';
    if (Task* found = findTask(tasks, 7)) found->done = true;
    std::cout << "after edit: " << tasks.at(0).done << '\n';
    if (!findTask(tasks, 99)) std::cout << "missing: 99\n";
}
