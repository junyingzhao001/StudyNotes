#include <concepts>
#include <iostream>

template <typename T>
requires (std::signed_integral<T> || std::floating_point<T>)
T clampZero(T value) {
    return value < T{0} ? T{0} : value;
}

int main() {
    std::cout << "boxes: " << clampZero(-3) << '\n';
    std::cout << "kg: " << clampZero(2.5) << '\n';
}
