#pragma once
#include <vector>
#include <thread>
#include <functional>
#include <atomic>
#include "MessageQueue.hpp"

/*
 * ThreadPool:
 * - Manages worker threads
 * - Uses MessageQueue (producer-consumer)
 * - Executes tasks asynchronously
 */
class ThreadPool {
private:
    std::vector<std::thread> workers;
    MessageQueue<std::function<void()>> taskQueue;
    std::atomic<bool> stop;

public:
    explicit ThreadPool(size_t threads);
    ~ThreadPool();

    void enqueue(std::function<void()> task);
};