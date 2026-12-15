#include <iostream>
#include <semaphore>
#include <stop_token>
#include <thread>

int main() {
    std::binary_semaphore firstPage{0}, resume{0};
    int exported = 0;
    std::jthread worker{[&](std::stop_token stop) {
        for (int page = 1; page <= 3; ++page) {
            if (stop.stop_requested()) break;
            ++exported;
            if (page == 1) {
                firstPage.release();
                resume.acquire(); // 教学用，等用户决定是否取消
            }
        }
    }};

    firstPage.acquire();
    worker.request_stop();
    resume.release();
    worker.join();
    std::cout << "exported: " << exported << "/3\n";
}
