#include "task_store.h"
#include <exception>
#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    try {
        TaskStore store;
        if (argc == 1) {
            for (const auto* line : {"add Learn C++", "add Write tests", "done 1",
                                     "done 2abc", "done 9", "list", "remove 1", "list"}) {
                std::cout << "> " << line << '\n' << execute(store, line);
            }
            return 0;
        }

        std::filesystem::path file;
        if (argc == 3 && std::string_view{argv[1]} == "--file" && *argv[2]) {
            file = std::filesystem::absolute(argv[2]);
            std::cout << "data: " << file << '\n';
            if (std::filesystem::exists(file)) store = TaskStore::load(file);
        } else if (argc != 2 || std::string_view{argv[1]} != "--interactive") {
            std::cerr << "usage: task_cli [--interactive | --file PATH]\n";
            return 2;
        }

        std::cout << "add TITLE | done ID | remove ID | list | quit\n";
        std::string line;
        while (std::cout << "> " && std::getline(std::cin, line) && line != "quit") {
            std::cout << execute(store, line, file);
        }
    } catch (const std::exception& error) {
        std::cerr << "failed: " << error.what() << '\n';
        return 1;
    }
}
