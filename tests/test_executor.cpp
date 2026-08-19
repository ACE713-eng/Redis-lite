#include "core/CommandExecutor.h"
#include <cassert>
#include <iostream>

void test_ping_and_echo() {
    CommandExecutor executor;
    assert(executor.execute("PING") == "+PONG\r\n");
    assert(executor.execute("PING \"hello\"") == "$5\r\nhello\r\n");
    assert(executor.execute("ECHO \"world\"") == "$5\r\nworld\r\n");
    std::cout << "[PASS] test_ping_and_echo\n";
}

void test_basic_crud() {
    CommandExecutor executor;
    assert(executor.execute("SET mykey myval") == "+OK\r\n");
    assert(executor.execute("GET mykey") == "$5\r\nmyval\r\n");
    assert(executor.execute("EXISTS mykey") == ":1\r\n");
    assert(executor.execute("EXISTS non_existing") == ":0\r\n");
    assert(executor.execute("GET non_existing") == "$-1\r\n");
    assert(executor.execute("DEL mykey") == ":1\r\n");
    assert(executor.execute("DEL mykey") == ":0\r\n");
    std::cout << "[PASS] test_basic_crud\n";
}

void test_numeric_ops() {
    CommandExecutor executor;
    assert(executor.execute("INCR count") == ":1\r\n");
    assert(executor.execute("INCR count") == ":2\r\n");
    assert(executor.execute("INCRBY count 5") == ":7\r\n");
    assert(executor.execute("DECR count") == ":6\r\n");
    assert(executor.execute("DECRBY count 10") == ":-4\r\n");
    std::cout << "[PASS] test_numeric_ops\n";
}

void test_multi_and_string_ops() {
    CommandExecutor executor;
    assert(executor.execute("MSET k1 v1 k2 v2") == "+OK\r\n");
    assert(executor.execute("STRLEN k1") == ":2\r\n");
    assert(executor.execute("APPEND k1 _suffix") == ":9\r\n");
    assert(executor.execute("GET k1") == "$9\r\nv1_suffix\r\n");
    assert(executor.execute("MGET k1 k2 missing") == "*3\r\n$9\r\nv1_suffix\r\n$2\r\nv2\r\n$-1\r\n");
    std::cout << "[PASS] test_multi_and_string_ops\n";
}

void test_error_handling() {
    CommandExecutor executor;
    assert(executor.execute("UNKNOWN_CMD") == "-ERR unknown command 'UNKNOWN_CMD'\r\n");
    assert(executor.execute("SET only_one_arg") == "-ERR wrong number of arguments for 'SET' command\r\n");
    assert(executor.execute("GET") == "-ERR wrong number of arguments for 'GET' command\r\n");
    std::cout << "[PASS] test_error_handling\n";
}

int main() {
    std::cout << "Running CommandExecutor unit tests...\n";
    test_ping_and_echo();
    test_basic_crud();
    test_numeric_ops();
    test_multi_and_string_ops();
    test_error_handling();
    std::cout << "All CommandExecutor tests passed successfully!\n";
    return 0;
}
