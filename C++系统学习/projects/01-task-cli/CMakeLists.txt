add_library(task_core STATIC src/task_store.cpp src/command.cpp src/task_file.cpp)
target_include_directories(task_core PUBLIC include)

add_executable(task_cli src/main.cpp)
target_link_libraries(task_cli PRIVATE task_core)

add_executable(task_tests tests/task_tests.cpp)
target_link_libraries(task_tests PRIVATE task_core)
