#include "KVStore.h"

void KVStore::set(const std::string& key, const std::string& value) {
    data[key] = value;
}

std::string KVStore::get(const std::string& key) const {
    auto it = data.find(key);
    if (it != data.end()) {
        return it->second;
    }
    return "";
}

bool KVStore::del(const std::string& key) {
    return data.erase(key) > 0;
}

bool KVStore::exists(const std::string& key) const {
    return data.find(key) != data.end();
}
