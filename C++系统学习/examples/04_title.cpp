#include <iostream>
#include <string>

void markUrgent(std::string& title) {
    title = "[!] " + title;
}

void print(const std::string& title) {
    std::cout << title << '\n';
}

int main() {
    std::string task = "Review PR";
    auto preview = [task]() mutable {
        markUrgent(task); // 修改捕获时复制的标题
        print(task);
    };

    preview();
    print(task);
    markUrgent(task);
    print(task);
}
