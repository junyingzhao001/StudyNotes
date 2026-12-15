#include <iostream>

enum class State { pending, paid, shipped, cancelled };

bool cancel(State& state) {
    switch (state) {
        case State::pending:
        case State::paid:
            state = State::cancelled;
            return true;
        case State::shipped:
        case State::cancelled:
            return false;
    }
    return false;
}

int main() {
    State order = State::paid;
    std::cout << std::boolalpha;
    std::cout << "first cancel: " << cancel(order) << '\n';
    std::cout << "retry: " << cancel(order) << '\n';
    State parcel = State::shipped;
    std::cout << "after shipping: " << cancel(parcel) << '\n';
}
