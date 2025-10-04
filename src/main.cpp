#include "server.h"
#include <iostream>

#ifndef PORT
#define PORT 6379
#endif

#ifndef THREADS
#define THREADS 4
#endif

#ifndef AOF_FILE
#define AOF_FILE "keystore.aof"
#endif

int main() {
    try {
        Server server(PORT, THREADS, AOF_FILE);
        server.run();
    } catch (const std::runtime_error& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
