#ifndef SERVER_H
#define SERVER_H

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <shared_mutex>
#include <fstream>
#include "parser.h"
#include "thread_pool.h"

class Server {
public:
    Server(int port, int threads, const std::string& aof_file);
    void run();

private:
    void load_aof();

    int port;
    int server_fd;
    Parser parser;
    std::unordered_map<std::string, std::string> store;
    ThreadPool pool;
    std::shared_mutex store_mutex;

    std::unordered_map<std::string, std::vector<int>> channels;
    std::mutex channel_mutex;

    std::string aof_file_path;
    std::ofstream aof_file;
};

#endif // SERVER_H
