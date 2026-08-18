#ifndef COMMANDPARSER_H
#define COMMANDPARSER_H

#include <string>
#include <vector>

struct ParsedCommand {
    std::string name;                  // Uppercase command name (e.g., "SET", "GET")
    std::vector<std::string> args;     // Arguments excluding the command name
    std::vector<std::string> rawTokens;// All tokens including the command name
    bool isValid = false;
};

class CommandParser {
public:
    // Parses raw input (auto-detects RESP array or Inline format) into tokens
    static std::vector<std::string> tokenize(const std::string& input);

    // Parses raw input into a structured ParsedCommand
    static ParsedCommand parse(const std::string& input);

    // Parse inline command format: e.g. "SET key \"hello world\""
    static std::vector<std::string> parseInline(const std::string& input);

    // Parse RESP array format: e.g. "*3\r\n$3\r\nSET\r\n$3\r\nfoo\r\n$3\r\nbar\r\n"
    static std::vector<std::string> parseRESP(const std::string& input);

    // RESP Response formatters / serializers
    static std::string formatSimpleString(const std::string& str);
    static std::string formatError(const std::string& message);
    static std::string formatInteger(long long value);
    static std::string formatBulkString(const std::string& str);
    static std::string formatNullBulkString();
    static std::string formatArray(const std::vector<std::string>& elements);

    // Helper utilities
    static std::string trim(const std::string& str);
    static std::string toUpper(const std::string& str);
};

#endif // COMMANDPARSER_H
