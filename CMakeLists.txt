cmake_minimum_required(VERSION 3.15)
project(RedisLite VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core
    ${CMAKE_CURRENT_SOURCE_DIR}/src/server
    ${CMAKE_CURRENT_SOURCE_DIR}/src/parser
    ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
    ${CMAKE_CURRENT_SOURCE_DIR}/src/store
)

# Core library sources
set(REDIS_LITE_CORE_SOURCES
    src/utils/Logger.cpp
    src/store/KVStore.cpp
    src/parser/CommandParser.cpp
    src/core/CommandExecutor.cpp
    src/server/Server.cpp
)

# Main Server Executable
add_executable(redis-server
    src/main.cpp
    ${REDIS_LITE_CORE_SOURCES}
)

if (WIN32)
    target_link_libraries(redis-server PRIVATE ws2_32)
endif()

# Unit Tests Executable
add_executable(test_kvstore
    tests/test_kvstore.cpp
    src/store/KVStore.cpp
    src/utils/Logger.cpp
)

if (WIN32)
    target_link_libraries(test_kvstore PRIVATE ws2_32)
endif()

enable_testing()
add_test(NAME KVStoreTest COMMAND test_kvstore)
