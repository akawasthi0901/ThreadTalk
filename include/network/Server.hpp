#pragma once
#include "concurrency/ThreadPool.hpp"
#include "network/ISessionFactory.hpp"
#include <memory>

class Server {
private:
    int port;
    ThreadPool pool;
    std::unique_ptr<ISessionFactory> sessionFactory;

public:
    Server(int port, int threads, std::unique_ptr<ISessionFactory> sessionFactory);
    void start();
};