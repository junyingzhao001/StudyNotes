#include "frame.h"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#include <iostream>
#include <system_error>

int checked(int result, const char* action) {
    if (result < 0) throw std::system_error{errno, std::generic_category(), action};
    return result;
}

struct Socket {
    explicit Socket(int value) : fd{checked(value, "socket/accept")} {}
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    ~Socket() { ::close(fd); }
    int fd;
};

void sendMessage(int fd, std::string_view body) {
    const auto bytes = encodeFrame(body);
    std::size_t sent = 0;
    while (sent < bytes.size()) {
        const auto n = ::send(fd, bytes.data() + sent, bytes.size() - sent, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) throw std::system_error{errno, std::generic_category(), "send"};
        if (n == 0) throw std::runtime_error{"send stalled"};
        sent += static_cast<std::size_t>(n);
    }
}

// 本次练习每个方向只有一条消息，每次最多读 3 字节。
std::string receiveOne(int fd) {
    FrameParser parser;
    char chunk[3];
    for (;;) {
        const auto n = ::recv(fd, chunk, sizeof chunk, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) throw std::system_error{errno, std::generic_category(), "recv"};
        if (n == 0) throw std::runtime_error{"peer closed before a complete frame"};
        auto messages = parser.push({chunk, static_cast<std::size_t>(n)});
        if (!messages.empty()) return messages.front();
    }
}

int main() {
    try {
        Socket listener{::socket(AF_INET, SOCK_STREAM, 0)};
        sockaddr_in address{};
        address.sin_family = AF_INET;
        address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        address.sin_port = 0; // 仅本机，让系统分配空闲端口
        auto* addr = reinterpret_cast<sockaddr*>(&address);
        socklen_t length = sizeof address;
        checked(::bind(listener.fd, addr, length), "bind");
        checked(::listen(listener.fd, 1), "listen");
        checked(::getsockname(listener.fd, addr, &length), "getsockname");

        Socket client{::socket(AF_INET, SOCK_STREAM, 0)};
        checked(::connect(client.fd, addr, length), "connect");
        Socket server{::accept(listener.fd, nullptr, nullptr)};
        sendMessage(client.fd, "ping");
        const auto request = receiveOne(server.fd);
        std::cout << "server got: " << request << '\n';
        sendMessage(server.fd, request == "ping" ? "pong" : "unknown");
        std::cout << "client got: " << receiveOne(client.fd) << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
