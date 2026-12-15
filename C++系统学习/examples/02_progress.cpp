#include <iostream>

int main() {
    const int finished = 2;
    const int total = 3;
    if (total == 0) {
        std::cout << "no tasks\n";
        return 0;
    }

    const int wrong = finished / total * 100;
    const double percent = 100.0 * finished / total;
    std::cout << "integer: " << wrong << "%\n";
    std::cout << "progress: " << percent << "%\n";
}
