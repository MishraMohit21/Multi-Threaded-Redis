#include "server.h"

#include <iostream>
#include <stdexcept>
#include <vector>

Server::Server(int port, int threads, const std::string& aof_file_path) : port(port), pool(threads), aof_file_path(aof_file_path) {
    load_aof();
    aof_file.open(this->aof_file_path, std::ios::app);
}

void Server::load_aof() {
    std::ifstream file(aof_file_path);
    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::vector<std::string> command = parser.parse(line);
        if (command.empty()) {
            continue;
        }
        if (command[0] == "SET") {
            store[command[1]] = command[2];
        } else if (command[0] == "DEL") {
            store.erase(command[1]);
        }
    }
}

void Server::run() {
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        throw std::runtime_error("socket failed");
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        throw std::runtime_error("setsockopt");
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        throw std::runtime_error("bind failed");
    }

    if (listen(server_fd, 3) < 0) {
        throw std::runtime_error("listen");
    }

    std::cout << "Server listening on port " << port << std::endl;

    while (true) {
        int new_socket;
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            throw std::runtime_error("accept");
        }

        pool.enqueue([this, new_socket] {
            while (true) {
                char buffer[1024] = {0};
                int valread = read(new_socket, buffer, 1024);
                if (valread == 0) {
                    close(new_socket);
                    break;
                }
                std::vector<std::string> command = parser.parse(buffer);

                std::string response;
                if (command.empty()) {
                    response = "(error) ERR empty command";
                } else if (command[0] == "SET") {
                    if (command.size() != 3) {
                        response = "(error) ERR wrong number of arguments for 'set' command";
                    } else {
                        aof_file << "SET " << command[1] << " " << command[2] << std::endl;
                        std::unique_lock<std::shared_mutex> lock(store_mutex);
                        store[command[1]] = command[2];
                        response = "OK";
                    }
                } else if (command[0] == "GET") {
                    if (command.size() != 2) {
                        response = "(error) ERR wrong number of arguments for 'get' command";
                    } else {
                        std::shared_lock<std::shared_mutex> lock(store_mutex);
                        if (store.count(command[1])) {
                            response = store[command[1]];
                        } else {
                            response = "(nil)";
                        }
                    }
                } else if (command[0] == "DEL") {
                    if (command.size() != 2) {
                        response = "(error) ERR wrong number of arguments for 'del' command";
                    } else {
                        aof_file << "DEL " << command[1] << std::endl;
                        std::unique_lock<std::shared_mutex> lock(store_mutex);
                        store.erase(command[1]);
                        response = "OK";
                    }
                } else if (command[0] == "SUBSCRIBE") {
                    if (command.size() != 2) {
                        response = "(error) ERR wrong number of arguments for 'subscribe' command";
                    } else {
                        std::unique_lock<std::mutex> lock(channel_mutex);
                        channels[command[1]].push_back(new_socket);
                        response = "OK";
                    }
                } else if (command[0] == "PUBLISH") {
                    if (command.size() != 3) {
                        response = "(error) ERR wrong number of arguments for 'publish' command";
                    } else {
                        std::unique_lock<std::mutex> lock(channel_mutex);
                        if (channels.count(command[1])) {
                            for (int socket : channels[command[1]]) {
                                send(socket, command[2].c_str(), command[2].length(), 0);
                            }
                        }
                        response = "OK";
                    }
                } else {
                    response = "(error) ERR unknown command";
                }

                if (command.empty() || command[0] != "SUBSCRIBE") {
                    send(new_socket, response.c_str(), response.length(), 0);
                }
            }
        });
    }
}
