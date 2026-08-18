#include "CommandParser.h"
#include <cassert>
#include <iostream>

void test_inline_basic() {
    ParsedCommand cmd = CommandParser::parse("SET mykey myval\r\n");
    assert(cmd.isValid);
    assert(cmd.name == "SET");
    assert(cmd.args.size() == 2);
    assert(cmd.args[0] == "mykey");
    assert(cmd.args[1] == "myval");
    std::cout << "[PASS] test_inline_basic\n";
}

void test_inline_case_insensitive() {
    ParsedCommand cmd = CommandParser::parse("get key1");
    assert(cmd.isValid);
    assert(cmd.name == "GET");
    assert(cmd.args.size() == 1);
    assert(cmd.args[0] == "key1");
    std::cout << "[PASS] test_inline_case_insensitive\n";
}

void test_inline_with_whitespace() {
    ParsedCommand cmd = CommandParser::parse("   DEL   key1   key2   key3   \n");
    assert(cmd.isValid);
    assert(cmd.name == "DEL");
    assert(cmd.args.size() == 3);
    assert(cmd.args[0] == "key1");
    assert(cmd.args[1] == "key2");
    assert(cmd.args[2] == "key3");
    std::cout << "[PASS] test_inline_with_whitespace\n";
}

void test_inline_with_quotes() {
    ParsedCommand cmd = CommandParser::parse("SET message \"Hello World Redis\"");
    assert(cmd.isValid);
    assert(cmd.name == "SET");
    assert(cmd.args.size() == 2);
    assert(cmd.args[0] == "message");
    assert(cmd.args[1] == "Hello World Redis");

    ParsedCommand cmdSingle = CommandParser::parse("SET user 'Alice in Wonderland'");
    assert(cmdSingle.isValid);
    assert(cmdSingle.name == "SET");
    assert(cmdSingle.args.size() == 2);
    assert(cmdSingle.args[0] == "user");
    assert(cmdSingle.args[1] == "Alice in Wonderland");
    std::cout << "[PASS] test_inline_with_quotes\n";
}

void test_inline_escaped_quotes() {
    ParsedCommand cmd = CommandParser::parse("SET json \"{\\\"key\\\": \\\"value\\\"}\"");
    assert(cmd.isValid);
    assert(cmd.name == "SET");
    assert(cmd.args.size() == 2);
    assert(cmd.args[0] == "json");
    assert(cmd.args[1] == "{\"key\": \"value\"}");
    std::cout << "[PASS] test_inline_escaped_quotes\n";
}

void test_resp_parsing() {
    std::string respInput = "*3\r\n$3\r\nSET\r\n$5\r\nmykey\r\n$7\r\nmyvalue\r\n";
    ParsedCommand cmd = CommandParser::parse(respInput);
    assert(cmd.isValid);
    assert(cmd.name == "SET");
    assert(cmd.args.size() == 2);
    assert(cmd.args[0] == "mykey");
    assert(cmd.args[1] == "myvalue");

    std::string pingInput = "*1\r\n$4\r\nPING\r\n";
    ParsedCommand pingCmd = CommandParser::parse(pingInput);
    assert(pingCmd.isValid);
    assert(pingCmd.name == "PING");
    assert(pingCmd.args.empty());
    std::cout << "[PASS] test_resp_parsing\n";
}

void test_empty_and_invalid() {
    ParsedCommand cmdEmpty = CommandParser::parse("");
    assert(!cmdEmpty.isValid);

    ParsedCommand cmdSpaces = CommandParser::parse("   \r\n\t ");
    assert(!cmdSpaces.isValid);
    std::cout << "[PASS] test_empty_and_invalid\n";
}

void test_formatters() {
    assert(CommandParser::formatSimpleString("OK") == "+OK\r\n");
    assert(CommandParser::formatSimpleString("PONG") == "+PONG\r\n");
    assert(CommandParser::formatError("unknown command") == "-ERR unknown command\r\n");
    assert(CommandParser::formatError("ERR syntax error") == "-ERR syntax error\r\n");
    assert(CommandParser::formatInteger(100) == ":100\r\n");
    assert(CommandParser::formatInteger(-5) == ":-5\r\n");
    assert(CommandParser::formatBulkString("hello") == "$5\r\nhello\r\n");
    assert(CommandParser::formatBulkString("") == "$0\r\n\r\n");
    assert(CommandParser::formatNullBulkString() == "$-1\r\n");

    std::vector<std::string> arr = {"key1", "key2"};
    std::string expectedArr = "*2\r\n$4\r\nkey1\r\n$4\r\nkey2\r\n";
    assert(CommandParser::formatArray(arr) == expectedArr);
    std::cout << "[PASS] test_formatters\n";
}

int main() {
    std::cout << "Running CommandParser unit tests...\n";
    test_inline_basic();
    test_inline_case_insensitive();
    test_inline_with_whitespace();
    test_inline_with_quotes();
    test_inline_escaped_quotes();
    test_resp_parsing();
    test_empty_and_invalid();
    test_formatters();
    std::cout << "All CommandParser tests passed successfully!\n";
    return 0;
}
