cmake_minimum_required(VERSION 3.10)
project(key_value_store)

set(CMAKE_CXX_STANDARD 17)

option(PORT "Port to run the server on" 6379)
option(THREADS "Number of threads in the thread pool" 4)
option(AOF_FILE "Path to the AOF file" "keystore.aof")

add_executable(key_value_store src/main.cpp src/server.cpp src/thread_pool.cpp src/parser.cpp)
add_executable(benchmark tests/benchmark.cpp)

target_compile_definitions(key_value_store PRIVATE PORT=${PORT} THREADS=${THREADS} AOF_FILE=\"${AOF_FILE}\")
