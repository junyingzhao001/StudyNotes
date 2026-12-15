#include <iostream>
#include <string>
#include <string_view>

class Channel {
public:
    virtual ~Channel() = default;
    virtual void send(std::string_view message) = 0;
};

class Console : public Channel {
public:
    void send(std::string_view message) override {
        std::cout << "console: " << message << '\n';
    }
};

class Inbox : public Channel {
public:
    void send(std::string_view message) override { last = message; }
    std::string last;
};

void onTaskDone(Channel& channel) {
    channel.send("task completed");
}

int main() {
    Console console;
    Inbox inbox;
    onTaskDone(console);
    onTaskDone(inbox);
    std::cout << "inbox: " << inbox.last << '\n';
}
