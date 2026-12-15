#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Task {
    int id;
    std::string title;
    bool done;
};

int main() {
    std::vector<Task> tasks{{3, "Ship", false}, {1, "Build", true}, {2, "Test", false}};
    std::ranges::sort(tasks, {}, &Task::id);
    auto pending = [](const Task& task) { return !task.done; };
    auto first = std::ranges::find_if(tasks, pending);
    if (first != tasks.end()) std::cout << "next: " << first->title << '\n';
    std::cout << "pending: " << std::ranges::count_if(tasks, pending) << '\n';
}
