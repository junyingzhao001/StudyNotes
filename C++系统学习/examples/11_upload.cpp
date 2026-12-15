#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Photo {
    std::string name;
};

int main() {
    auto draft = std::make_unique<Photo>("raw.jpg");
    Photo preview = *draft;       // 复制照片信息
    preview.name = "thumb.jpg";

    auto upload = std::move(draft);  // 把唯一的所有权交给上传任务
    std::cout << "preview: " << preview.name << '\n';
    std::cout << "draft empty: " << std::boolalpha << (draft == nullptr) << '\n';
    std::cout << "upload: " << upload->name << '\n';

    auto page = std::make_shared<std::string>("gallery");
    std::weak_ptr<std::string> observer = page;
    page.reset(); // 模拟页面关闭
    if (auto current = observer.lock()) {
        std::cout << "update " << *current << '\n';
    } else {
        std::cout << "skip closed page\n";
    }
}
