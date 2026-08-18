#include "CommandParser.h"
#include <algorithm>
#include <cctype>
#include <sstream>

std::string CommandParser::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

std::string CommandParser::toUpper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return result;
}

std::vector<std::string> CommandParser::parseInline(const std::string& input) {
    std::vector<std::string> tokens;
    std::string current;
    bool inDoubleQuotes = false;
    bool inSingleQuotes = false;
    bool escape = false;

    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];

        if (escape) {
            if (c == 'n') current += '\n';
            else if (c == 'r') current += '\r';
            else if (c == 't') current += '\t';
            else current += c;
            escape = false;
            continue;
        }

        if (c == '\\' && (inDoubleQuotes || inSingleQuotes)) {
            escape = true;
            continue;
        }

        if (c == '"' && !inSingleQuotes) {
            inDoubleQuotes = !inDoubleQuotes;
            continue;
        }

        if (c == '\'' && !inDoubleQuotes) {
            inSingleQuotes = !inSingleQuotes;
            continue;
        }

        if (std::isspace(static_cast<unsigned char>(c)) && !inDoubleQuotes && !inSingleQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current += c;
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}

std::vector<std::string> CommandParser::parseRESP(const std::string& input) {
    std::vector<std::string> tokens;
    size_t pos = 0;

    // Must start with '*'
    if (pos >= input.length() || input[pos] != '*') {
        return tokens;
    }
    pos++;

    // Find end of line for argument count
    size_t crlf = input.find("\r\n", pos);
    size_t lf = input.find('\n', pos);
    size_t lineEnd = (crlf != std::string::npos && crlf < lf) ? crlf : lf;
    if (lineEnd == std::string::npos) {
        return tokens;
    }

    std::string countStr = input.substr(pos, lineEnd - pos);
    int count = 0;
    try {
        count = std::stoi(countStr);
    } catch (...) {
        return tokens;
    }

    if (count <= 0) {
        return tokens;
    }

    pos = (crlf != std::string::npos && crlf < lf) ? crlf + 2 : lf + 1;

    for (int i = 0; i < count; ++i) {
        if (pos >= input.length()) {
            return {}; // Incomplete RESP input
        }

        if (input[pos] != '$') {
            return {}; // Expected bulk string indicator '$'
        }
        pos++;

        crlf = input.find("\r\n", pos);
        lf = input.find('\n', pos);
        lineEnd = (crlf != std::string::npos && crlf < lf) ? crlf : lf;
        if (lineEnd == std::string::npos) {
            return {};
        }

        std::string lenStr = input.substr(pos, lineEnd - pos);
        int len = 0;
        try {
            len = std::stoi(lenStr);
        } catch (...) {
            return {};
        }

        pos = (crlf != std::string::npos && crlf < lf) ? crlf + 2 : lf + 1;

        if (len < 0) {
            tokens.push_back(""); // Null bulk string representation
            continue;
        }

        if (pos + static_cast<size_t>(len) > input.length()) {
            return {}; // Incomplete data
        }

        std::string token = input.substr(pos, len);
        tokens.push_back(token);
        pos += len;

        // Skip trailing \r\n or \n
        if (pos < input.length() && input[pos] == '\r') {
            pos++;
        }
        if (pos < input.length() && input[pos] == '\n') {
            pos++;
        }
    }

    return tokens;
}

std::vector<std::string> CommandParser::tokenize(const std::string& input) {
    std::string trimmed = trim(input);
    if (trimmed.empty()) {
        return {};
    }

    if (trimmed.front() == '*') {
        std::vector<std::string> respTokens = parseRESP(trimmed);
        if (!respTokens.empty()) {
            return respTokens;
        }
    }

    return parseInline(trimmed);
}

ParsedCommand CommandParser::parse(const std::string& input) {
    ParsedCommand cmd;
    std::vector<std::string> tokens = tokenize(input);

    if (tokens.empty()) {
        cmd.isValid = false;
        return cmd;
    }

    cmd.name = toUpper(tokens[0]);
    cmd.args = std::vector<std::string>(tokens.begin() + 1, tokens.end());
    cmd.rawTokens = tokens;
    cmd.isValid = true;
    return cmd;
}

std::string CommandParser::formatSimpleString(const std::string& str) {
    return "+" + str + "\r\n";
}

std::string CommandParser::formatError(const std::string& message) {
    if (message.rfind("ERR", 0) == 0 || message.rfind("WRONGTYPE", 0) == 0) {
        return "-" + message + "\r\n";
    }
    return "-ERR " + message + "\r\n";
}

std::string CommandParser::formatInteger(long long value) {
    return ":" + std::to_string(value) + "\r\n";
}

std::string CommandParser::formatBulkString(const std::string& str) {
    return "$" + std::to_string(str.length()) + "\r\n" + str + "\r\n";
}

std::string CommandParser::formatNullBulkString() {
    return "$-1\r\n";
}

std::string CommandParser::formatArray(const std::vector<std::string>& elements) {
    std::string result = "*" + std::to_string(elements.size()) + "\r\n";
    for (const auto& elem : elements) {
        result += formatBulkString(elem);
    }
    return result;
}
