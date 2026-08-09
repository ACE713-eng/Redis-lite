# Redis-lite

A lightweight in-memory key-value store inspired by Redis, implemented in modern C++.

## Project Structure

```
Redis-lite/
│
├── src/
│   ├── main.cpp
│   │
│   ├── store/
│   │   ├── KVStore.h
│   │   └── KVStore.cpp
│   │
│   ├── parser/
│   │   ├── CommandParser.h
│   │   └── CommandParser.cpp
│   │
│   ├── server/
│   │   ├── Server.h
│   │   └── Server.cpp
│   │
│   └── utils/
│       ├── Logger.h
│       └── Logger.cpp
│
├── tests/
│   └── test_kvstore.cpp
│
├── data/
│   ├── data.log
│   └── snapshot.rdb
│
├── Makefile
├── README.md
└── .gitignore
```

## Features

- In-memory key-value storage (`SET`, `GET`, `DEL`, `EXISTS`, `KEYS`, `DBSIZE`, `FLUSHALL`)
- Key expiration and TTL management
- Redis RESP protocol parser & Inline command support
- Snapshot persistence (`SAVE`, RDB format loading)
- Multi-client TCP socket server
- Zero external dependencies

## Building and Running

### Using Make
```bash
# Build both server and tests
make

# Run unit tests
make test

# Start redis-lite server
make run
```

### Using CMake
```bash
cmake -B build
cmake --build build
./build/redis-server
```
