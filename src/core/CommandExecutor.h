#ifndef COMMANDEXECUTOR_H
#define COMMANDEXECUTOR_H

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "parser/CommandParser.h"
#include "store/KVStore.h"

class CommandExecutor {
public:
    using CommandHandler = std::function<std::string(const std::vector<std::string>&)>;

    struct CommandSpec {
        std::string name;
        int minArgs;   // Minimum number of arguments (excluding command name)
        int maxArgs;   // Maximum number of arguments (-1 for unlimited)
        CommandHandler handler;
        std::string description;
    };

    // Constructors
    explicit CommandExecutor(KVStore& store);
    CommandExecutor();
    ~CommandExecutor() = default;

    // Execute parsed command and return RESP formatted response
    std::string execute(const ParsedCommand& cmd);

    // Parse raw input string and execute
    std::string execute(const std::string& rawInput);

    // Register or override a custom command
    void registerCommand(const std::string& name,
                         int minArgs,
                         int maxArgs,
                         CommandHandler handler,
                         const std::string& description = "");

    // Query commands
    bool hasCommand(const std::string& name) const;
    std::vector<std::string> getRegisteredCommands() const;

    // Access underlying KVStore
    KVStore& getStore();
    const KVStore& getStore() const;

private:
    KVStore* storePtr;
    std::unique_ptr<KVStore> ownedStore;
    std::unordered_map<std::string, CommandSpec> commandRegistry;

    // Initialize standard Redis commands
    void registerDefaultCommands();

    // Built-in command handlers
    std::string handlePing(const std::vector<std::string>& args);
    std::string handleEcho(const std::vector<std::string>& args);
    std::string handleSet(const std::vector<std::string>& args);
    std::string handleGet(const std::vector<std::string>& args);
    std::string handleDel(const std::vector<std::string>& args);
    std::string handleExists(const std::vector<std::string>& args);
    std::string handleIncr(const std::vector<std::string>& args);
    std::string handleDecr(const std::vector<std::string>& args);
    std::string handleIncrBy(const std::vector<std::string>& args);
    std::string handleDecrBy(const std::vector<std::string>& args);
    std::string handleAppend(const std::vector<std::string>& args);
    std::string handleStrlen(const std::vector<std::string>& args);
    std::string handleMSet(const std::vector<std::string>& args);
    std::string handleMGet(const std::vector<std::string>& args);
    std::string handleFlushAll(const std::vector<std::string>& args);
    std::string handleDbSize(const std::vector<std::string>& args);
    std::string handleType(const std::vector<std::string>& args);
    std::string handleCommand(const std::vector<std::string>& args);
    std::string handleQuit(const std::vector<std::string>& args);

    // Helper for invalid argument count error
    std::string formatArityError(const std::string& cmdName) const;
};

#endif // COMMANDEXECUTOR_H
