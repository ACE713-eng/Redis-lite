#include "CommandExecutor.h"
#include <algorithm>
#include <stdexcept>

CommandExecutor::CommandExecutor(KVStore& store)
    : storePtr(&store), ownedStore(nullptr) {
    registerDefaultCommands();
}

CommandExecutor::CommandExecutor()
    : ownedStore(std::make_unique<KVStore>()), storePtr(ownedStore.get()) {
    registerDefaultCommands();
}

void CommandExecutor::registerCommand(const std::string& name,
                                     int minArgs,
                                     int maxArgs,
                                     CommandHandler handler,
                                     const std::string& description) {
    std::string upperName = CommandParser::toUpper(name);
    commandRegistry[upperName] = CommandSpec{upperName, minArgs, maxArgs, std::move(handler), description};
}

bool CommandExecutor::hasCommand(const std::string& name) const {
    return commandRegistry.find(CommandParser::toUpper(name)) != commandRegistry.end();
}

std::vector<std::string> CommandExecutor::getRegisteredCommands() const {
    std::vector<std::string> names;
    names.reserve(commandRegistry.size());
    for (const auto& pair : commandRegistry) {
        names.push_back(pair.first);
    }
    return names;
}

KVStore& CommandExecutor::getStore() {
    return *storePtr;
}

const KVStore& CommandExecutor::getStore() const {
    return *storePtr;
}

std::string CommandExecutor::formatArityError(const std::string& cmdName) const {
    return CommandParser::formatError("wrong number of arguments for '" + CommandParser::toUpper(cmdName) + "' command");
}

std::string CommandExecutor::execute(const ParsedCommand& cmd) {
    if (!cmd.isValid || cmd.name.empty()) {
        return CommandParser::formatError("unknown command ''");
    }

    auto it = commandRegistry.find(cmd.name);
    if (it == commandRegistry.end()) {
        return CommandParser::formatError("unknown command '" + cmd.name + "'");
    }

    const CommandSpec& spec = it->second;
    int numArgs = static_cast<int>(cmd.args.size());

    if (numArgs < spec.minArgs || (spec.maxArgs >= 0 && numArgs > spec.maxArgs)) {
        return formatArityError(cmd.name);
    }

    try {
        return spec.handler(cmd.args);
    } catch (const std::exception& ex) {
        return CommandParser::formatError(ex.what());
    } catch (...) {
        return CommandParser::formatError("internal server error during command execution");
    }
}

std::string CommandExecutor::execute(const std::string& rawInput) {
    ParsedCommand cmd = CommandParser::parse(rawInput);
    return execute(cmd);
}

void CommandExecutor::registerDefaultCommands() {
    registerCommand("PING", 0, 1, [this](const std::vector<std::string>& args) {
        return handlePing(args);
    }, "Ping the server");

    registerCommand("ECHO", 1, 1, [this](const std::vector<std::string>& args) {
        return handleEcho(args);
    }, "Echo the given string");

    registerCommand("SET", 2, -1, [this](const std::vector<std::string>& args) {
        return handleSet(args);
    }, "Set key to hold string value");

    registerCommand("GET", 1, 1, [this](const std::vector<std::string>& args) {
        return handleGet(args);
    }, "Get the value of key");

    registerCommand("DEL", 1, -1, [this](const std::vector<std::string>& args) {
        return handleDel(args);
    }, "Delete one or more keys");

    registerCommand("EXISTS", 1, -1, [this](const std::vector<std::string>& args) {
        return handleExists(args);
    }, "Determine if key(s) exist");

    registerCommand("INCR", 1, 1, [this](const std::vector<std::string>& args) {
        return handleIncr(args);
    }, "Increment the integer value of a key by one");

    registerCommand("DECR", 1, 1, [this](const std::vector<std::string>& args) {
        return handleDecr(args);
    }, "Decrement the integer value of a key by one");

    registerCommand("INCRBY", 2, 2, [this](const std::vector<std::string>& args) {
        return handleIncrBy(args);
    }, "Increment the integer value of a key by the given amount");

    registerCommand("DECRBY", 2, 2, [this](const std::vector<std::string>& args) {
        return handleDecrBy(args);
    }, "Decrement the integer value of a key by the given amount");

    registerCommand("APPEND", 2, 2, [this](const std::vector<std::string>& args) {
        return handleAppend(args);
    }, "Append a value to a key");

    registerCommand("STRLEN", 1, 1, [this](const std::vector<std::string>& args) {
        return handleStrlen(args);
    }, "Get the length of the value stored in a key");

    registerCommand("MSET", 2, -1, [this](const std::vector<std::string>& args) {
        return handleMSet(args);
    }, "Set multiple keys to multiple values");

    registerCommand("MGET", 1, -1, [this](const std::vector<std::string>& args) {
        return handleMGet(args);
    }, "Get the values of all the given keys");

    registerCommand("FLUSHALL", 0, 0, [this](const std::vector<std::string>& args) {
        return handleFlushAll(args);
    }, "Remove all keys from the database");

    registerCommand("FLUSHDB", 0, 0, [this](const std::vector<std::string>& args) {
        return handleFlushAll(args);
    }, "Remove all keys from the database");

    registerCommand("DBSIZE", 0, 0, [this](const std::vector<std::string>& args) {
        return handleDbSize(args);
    }, "Return the number of keys in the database");

    registerCommand("TYPE", 1, 1, [this](const std::vector<std::string>& args) {
        return handleType(args);
    }, "Determine the type stored at key");

    registerCommand("COMMAND", 0, -1, [this](const std::vector<std::string>& args) {
        return handleCommand(args);
    }, "Get array of Redis command details");

    registerCommand("QUIT", 0, 0, [this](const std::vector<std::string>& args) {
        return handleQuit(args);
    }, "Close the connection");
}

std::string CommandExecutor::handlePing(const std::vector<std::string>& args) {
    if (args.empty()) {
        return CommandParser::formatSimpleString("PONG");
    }
    return CommandParser::formatBulkString(args[0]);
}

std::string CommandExecutor::handleEcho(const std::vector<std::string>& args) {
    return CommandParser::formatBulkString(args[0]);
}

std::string CommandExecutor::handleSet(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        return formatArityError("SET");
    }
    storePtr->set(args[0], args[1]);
    return CommandParser::formatSimpleString("OK");
}

std::string CommandExecutor::handleGet(const std::vector<std::string>& args) {
    if (!storePtr->exists(args[0])) {
        return CommandParser::formatNullBulkString();
    }
    return CommandParser::formatBulkString(storePtr->get(args[0]));
}

std::string CommandExecutor::handleDel(const std::vector<std::string>& args) {
    int count = 0;
    for (const auto& key : args) {
        if (storePtr->del(key)) {
            count++;
        }
    }
    return CommandParser::formatInteger(count);
}

std::string CommandExecutor::handleExists(const std::vector<std::string>& args) {
    int count = 0;
    for (const auto& key : args) {
        if (storePtr->exists(key)) {
            count++;
        }
    }
    return CommandParser::formatInteger(count);
}

std::string CommandExecutor::handleIncr(const std::vector<std::string>& args) {
    try {
        long long val = storePtr->incr(args[0]);
        return CommandParser::formatInteger(val);
    } catch (...) {
        return CommandParser::formatError("value is not an integer or out of range");
    }
}

std::string CommandExecutor::handleDecr(const std::vector<std::string>& args) {
    try {
        long long val = storePtr->decr(args[0]);
        return CommandParser::formatInteger(val);
    } catch (...) {
        return CommandParser::formatError("value is not an integer or out of range");
    }
}

std::string CommandExecutor::handleIncrBy(const std::vector<std::string>& args) {
    long long delta = 0;
    try {
        delta = std::stoll(args[1]);
    } catch (...) {
        return CommandParser::formatError("value is not an integer or out of range");
    }

    if (!storePtr->exists(args[0])) {
        storePtr->set(args[0], std::to_string(delta));
        return CommandParser::formatInteger(delta);
    }

    try {
        long long current = std::stoll(storePtr->get(args[0]));
        current += delta;
        storePtr->set(args[0], std::to_string(current));
        return CommandParser::formatInteger(current);
    } catch (...) {
        return CommandParser::formatError("value is not an integer or out of range");
    }
}

std::string CommandExecutor::handleDecrBy(const std::vector<std::string>& args) {
    long long delta = 0;
    try {
        delta = std::stoll(args[1]);
    } catch (...) {
        return CommandParser::formatError("value is not an integer or out of range");
    }

    if (!storePtr->exists(args[0])) {
        storePtr->set(args[0], std::to_string(-delta));
        return CommandParser::formatInteger(-delta);
    }

    try {
        long long current = std::stoll(storePtr->get(args[0]));
        current -= delta;
        storePtr->set(args[0], std::to_string(current));
        return CommandParser::formatInteger(current);
    } catch (...) {
        return CommandParser::formatError("value is not an integer or out of range");
    }
}

std::string CommandExecutor::handleAppend(const std::vector<std::string>& args) {
    std::string current = storePtr->exists(args[0]) ? storePtr->get(args[0]) : "";
    current += args[1];
    storePtr->set(args[0], current);
    return CommandParser::formatInteger(static_cast<long long>(current.length()));
}

std::string CommandExecutor::handleStrlen(const std::vector<std::string>& args) {
    if (!storePtr->exists(args[0])) {
        return CommandParser::formatInteger(0);
    }
    return CommandParser::formatInteger(static_cast<long long>(storePtr->get(args[0]).length()));
}

std::string CommandExecutor::handleMSet(const std::vector<std::string>& args) {
    if (args.size() % 2 != 0) {
        return formatArityError("MSET");
    }
    for (size_t i = 0; i < args.size(); i += 2) {
        storePtr->set(args[i], args[i + 1]);
    }
    return CommandParser::formatSimpleString("OK");
}

std::string CommandExecutor::handleMGet(const std::vector<std::string>& args) {
    std::string result = "*" + std::to_string(args.size()) + "\r\n";
    for (const auto& key : args) {
        if (!storePtr->exists(key)) {
            result += CommandParser::formatNullBulkString();
        } else {
            result += CommandParser::formatBulkString(storePtr->get(key));
        }
    }
    return result;
}

std::string CommandExecutor::handleFlushAll(const std::vector<std::string>& /*args*/) {
    if (ownedStore) {
        ownedStore = std::make_unique<KVStore>();
        storePtr = ownedStore.get();
    }
    return CommandParser::formatSimpleString("OK");
}

std::string CommandExecutor::handleDbSize(const std::vector<std::string>& /*args*/) {
    return CommandParser::formatInteger(0);
}

std::string CommandExecutor::handleType(const std::vector<std::string>& args) {
    if (!storePtr->exists(args[0])) {
        return CommandParser::formatSimpleString("none");
    }
    return CommandParser::formatSimpleString("string");
}

std::string CommandExecutor::handleCommand(const std::vector<std::string>& /*args*/) {
    return CommandParser::formatSimpleString("OK");
}

std::string CommandExecutor::handleQuit(const std::vector<std::string>& /*args*/) {
    return CommandParser::formatSimpleString("OK");
}
