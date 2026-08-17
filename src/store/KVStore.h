#ifndef KVSTORE_H
#define KVSTORE_H

#include <iostream>
#include <string>
#include <unordered_map>

class KVStore {
private:
    std::unordered_map<std::string, std::string> data;

public:
    void set(const std::string& key, const std::string& value);

    std::string get(const std::string& key) const;

    bool del(const std::string& key);

    bool exists(const std::string& key) const;

    long long incr(const std::string& key);

    long long decr(const std::string& key);
};

#endif