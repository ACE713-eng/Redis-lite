#include "KVStore.h"

#include <stdexcept>

using namespace std;

void KVStore::set(const string &key, const string &value) { data[key] = value; }

string KVStore::get(const string &key) const {
  auto it = data.find(key);

  if (it == data.end()) {
    return "(nil)";
  }

  return it->second;
}

bool KVStore::del(const string &key) { return data.erase(key) > 0; }

bool KVStore::exists(const string &key) const {
  return data.find(key) != data.end();
}

long long KVStore::incr(const string &key) {
  auto it = data.find(key);

  if (it == data.end()) {
    data[key] = "1";
    return 1;
  }

  long long value;

  try {
    value = stoll(it->second);
  } catch (...) {
    throw runtime_error("value is not an integer");
  }

  ++value;
  it->second = to_string(value);

  return value;
}

long long KVStore::decr(const string &key) {
  auto it = data.find(key);

  if (it == data.end()) {
    data[key] = "-1";
    return -1;
  }

  long long value;

  try {
    value = stoll(it->second);
  } catch (...) {
    throw runtime_error("value is not an integer");
  }

  --value;
  it->second = to_string(value);

  return value;
}