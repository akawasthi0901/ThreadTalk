#include "network/Server.hpp"
#include "network/ClientSessionFactory.hpp"
#include "network/Socket.hpp"
#include "core/Logger.hpp"
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <cstring>

Server::Server(int port, int threads, std::unique_ptr<ISessionFactory> sessionFactory)
    : port(port)
    , pool(threads)
    , sessionFactory(std::move(sessionFactory)) {}

void Server::start() {
    int opt = 1;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    Logger::log(LogLevel::INFO, "Socket created");

    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = inet_addr("127.0.0.1");
    address.sin_port = htons(port);

    if (bind(serverSocket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    Logger::log(LogLevel::INFO, "Bind successful");

    if (listen(serverSocket, 10) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    Logger::log(LogLevel::INFO, "Listening on 127.0.0.1:" + std::to_string(port));

    while (true) {
        Logger::log(LogLevel::INFO, "Waiting for connection...");

        int clientSocket = accept(serverSocket, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        if (clientSocket < 0) {
            perror("accept");
            continue;
        }

        auto socket = std::make_shared<Socket>(clientSocket);
        std::shared_ptr<ISession> session = std::move(sessionFactory->createSession(socket));

        pool.enqueue([session]() mutable {
            session->start();
        });
    }
}

