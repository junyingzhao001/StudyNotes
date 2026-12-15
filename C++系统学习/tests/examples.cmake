# 参数每行一个预期输出。直接运行 Demo 不受测试数据影响。
function(check_output target)
    list(JOIN ARGN "|" lines)
    add_test(NAME ${target} COMMAND "${CMAKE_COMMAND}"
        "-DPROGRAM=$<TARGET_FILE:${target}>" "-DEXPECTED=${lines}"
        -P "${CMAKE_CURRENT_SOURCE_DIR}/tests/check_output.cmake")
    set_tests_properties(${target} PROPERTIES TIMEOUT 10)
endfunction()

check_output(hello "C++ is ready")
check_output(progress "integer: 0%" "progress: 66.6667%")
check_output(order "first cancel: true" "retry: false" "after shipping: false")
check_output(title "[!] Review PR" "Review PR" "[!] Review PR")
check_output(score "score: 100")
check_output(score_trace "raw: 120" "score: 100")
check_output(account "30 OK, balance=70" "90 rejected, balance=70"
    "0 rejected, balance=70" "-5 rejected, balance=70" "70 OK, balance=0" "negative balance")
check_output(class_lifecycle "before" "open database" "open file" "job ready" "export"
    "job finished" "close file" "close database" "after")
check_output(upload "preview: thumb.jpg" "draft empty: true" "upload: raw.jpg" "skip closed page")
check_output(notification "console: task completed" "inbox: task completed")
check_output(stock "boxes: 0" "kg: 2.5")
check_output(command_view "Learn C++ (9 bytes)" "你好 (6 bytes)" "original: add Learn C++")
check_output(tasks "after reserve: 0" "copy: true, original: false" "after edit: true" "missing: 99")
check_output(counts "bug: 2" "after find: 2" "docs: 0" "after []: 3")
check_output(todo "next: Test" "pending: 2")
check_output(task_cli "> add Learn C++" "added 1" "> add Write tests" "added 2" "> done 1" "OK"
    "> done 2abc" "error: expected one positive ID" "> done 9" "error: not found"
    "> list" "1 [x] Learn C++" "2 [ ] Write tests" "> remove 1" "OK" "> list" "2 [ ] Write tests")
check_output(file_tasks "1 [x] Learn \"C++\"")
check_output(stop_export "exported: 1/3")
check_output(tickets "sold: 1")
check_output(thread_queue "printed: 101" "printed: 102" "printed: 103"
    "full rejected: true" "closed rejected: true")
check_output(file_index "processed: 4" ".cpp: 2" "failed: empty path")
check_output(frame_parser "+2 bytes -> 0 frames" "+4 bytes -> 0 frames"
    "+10 bytes -> 2 frames" "hello" "bye" "frame too large")
if(TARGET tcp_local)
    check_output(tcp_local "server got: ping" "client got: pong")
endif()
foreach(target IN ITEMS task_tests frame_tests capacity)
    add_test(NAME ${target} COMMAND ${target})
    set_tests_properties(${target} PROPERTIES TIMEOUT 10)
endforeach()
