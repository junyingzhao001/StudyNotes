#include <iostream>
#include <stdexcept>

class Account {
public:
    explicit Account(int initial) : balance_(initial) {
        if (initial < 0) throw std::invalid_argument{"negative balance"};
    }

    bool withdraw(int amount) {
        if (amount <= 0 || amount > balance_) return false;
        balance_ -= amount;
        return true;
    }

    int balance() const { return balance_; }

private:
    int balance_;
};

int main() {
    Account wallet{100};
    for (int amount : {30, 90, 0, -5, 70}) {
        const bool ok = wallet.withdraw(amount);
        std::cout << amount << (ok ? " OK" : " rejected")
                  << ", balance=" << wallet.balance() << '\n';
    }
    try {
        Account invalid{-1};
    } catch (const std::invalid_argument& error) {
        std::cout << error.what() << '\n';
    }
}
