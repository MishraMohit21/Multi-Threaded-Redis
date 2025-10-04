# Multi-threaded Key-Value Store

This is a simple multi-threaded key-value store written in C++. It is inspired by Redis and implements a subset of its features.

## Features

*   **Multi-threaded:** Handles multiple client connections concurrently using a thread pool.
*   **Key-Value Store:** Supports `SET`, `GET`, and `DEL` commands.
*   **Pub/Sub:** Supports `SUBSCRIBE` and `PUBLISH` commands for basic messaging.
*   **Persistence:** Supports Append-Only File (AOF) persistence to save and restore data.

## Building

To build the project, you will need a C++17 compiler and CMake.

```bash
# Create a build directory
mkdir build
cd build

# Configure the project
cmake ..

# Build the project
make
```

This will create two executables: `key_value_store` (the server) and `benchmark` (the benchmark client).

## Running

To run the server:

```bash
./key_value_store
```

The server will start on the default port (6379). You can specify a different port, number of threads, and AOF file path using the following options:

```bash
cake -DPORT=8080 -DTHREADS=8 -DAOF_FILE=my_keystore.aof ..
```

To run the benchmark client:

```bash
./benchmark <port> <num_requests> "<command>"
```

For example:

```bash
./benchmark 8080 100000 "SET key value"
```

## Commands

*   `SET key value`: Set the value of a key.
*   `GET key`: Get the value of a key.
*   `DEL key`: Delete a key.
*   `SUBSCRIBE channel`: Subscribe to a channel.
*   `PUBLISH channel message`: Publish a message to a channel.
