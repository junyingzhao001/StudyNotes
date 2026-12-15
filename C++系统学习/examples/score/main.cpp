#include "score.h"
#include <iostream>

int main() {
    const int score = grades::normalize(120);
    std::cout << "score: " << score << '\n';
}
