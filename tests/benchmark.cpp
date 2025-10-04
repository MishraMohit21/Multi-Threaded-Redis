#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <port> <num_requests> <command>" << std::endl;
        return 1;
    }

    int port = std::stoi(argv[1]);
    int num_requests = std::stoi(argv[2]);
    std::string command = argv[3];

    int sock = 0;
    struct sockaddr_in serv_addr;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        std::cerr << "Socket creation error" << std::endl;
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        std::cerr << "Invalid address/ Address not supported" << std::endl;
        return 1;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        std::cerr << "Connection Failed" << std::endl;
        return 1;
    }

    auto start = std::chrono::high_resolution_clock::now();

    for (int i = 0; i < num_requests; ++i) {
        send(sock, command.c_str(), command.length(), 0);
    }

    for (int i = 0; i < num_requests; ++i) {
        char buffer[1024] = {0};
        read(sock, buffer, 1024);
    }

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;

    std::cout << "Total time: " << elapsed.count() << "s" << std::endl;
    std::cout << "Requests per second: " << num_requests / elapsed.count() << std::endl;

    close(sock);

    return 0;
}
