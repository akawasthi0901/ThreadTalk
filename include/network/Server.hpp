#pragma once
#include "concurrency/ThreadPool.hpp"
#include "system/ClientRegistry.hpp"
#include "system/EventBus.hpp"

class Server {
private:
    int port;
    int serverSocket;
    ThreadPool pool;
    ClientRegistry registry;
    EventBus bus;

public:
    Server(int port, int threads);
    void start();
};