#include <iostream>
#include <mutex>
#include <thread>

class TicketOffice {
public:
    bool book() {
        std::lock_guard guard{mutex_};
        if (remaining_ == 0) return false;
        --remaining_;
        return true;
    }

private:
    int remaining_ = 1;
    std::mutex mutex_;
};

int main() {
    TicketOffice office;
    bool alice = false, bob = false;
    std::jthread a{[&] { alice = office.book(); }};
    std::jthread b{[&] { bob = office.book(); }};
    a.join();
    b.join();
    std::cout << "sold: " << (alice + bob) << '\n';
}
