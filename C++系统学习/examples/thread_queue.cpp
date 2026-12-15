#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

class PrintQueue {
public:
    bool submit(int id) {
        {
            std::lock_guard lock{mutex_};
            if (closed_ || jobs_.size() >= 3) return false;
            jobs_.push(id);
        }
        ready_.notify_one();
        return true;
    }

    void close() {
        {
            std::lock_guard lock{mutex_};
            closed_ = true;
        }
        ready_.notify_all();
    }

    void run() {
        for (;;) {
            int id;
            {
                std::unique_lock lock{mutex_};
                ready_.wait(lock, [this] { return closed_ || !jobs_.empty(); });
                if (jobs_.empty()) return; // 醒来仍为空，说明已经关闭
                id = jobs_.front();
                jobs_.pop();
            }
            std::cout << "printed: " << id << '\n'; // 离开锁的范围后才打印
        }
    }

private:
    std::mutex mutex_;
    std::condition_variable ready_;
    std::queue<int> jobs_;
    bool closed_ = false;
};

int main() {
    PrintQueue queue;
    queue.submit(101);
    queue.submit(102);
    queue.submit(103);
    const bool full = !queue.submit(104); // 先填满再启动，结果可重复
    std::jthread printer{[&] { queue.run(); }};
    queue.close();
    printer.join();
    std::cout << std::boolalpha << "full rejected: " << full << '\n';
    std::cout << "closed rejected: " << !queue.submit(105) << '\n';
}
