#include <iostream>
#include <string>
#include <utility>

// 用输出模拟打开和关闭，观察顺序。这里不连接数据库。
class Session {
public:
    explicit Session(std::string name) : name_(std::move(name)) {
        std::cout << "open " << name_ << '\n';
    }
    ~Session() { std::cout << "close " << name_ << '\n'; }

private:
    std::string name_;
};

class ExportJob {
public:
    ExportJob() { std::cout << "job ready\n"; }
    ~ExportJob() { std::cout << "job finished\n"; }

private:
    Session database_{"database"};
    Session output_{"file"};
};

int main() {
    std::cout << "before\n";
    {
        ExportJob job;
        std::cout << "export\n";
    }
    std::cout << "after\n";
}
