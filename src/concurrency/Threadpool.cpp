#include "concurrency/ThreadPool.hpp"
#include "core/Logger.hpp"

ThreadPool::ThreadPool(size_t threads) : stop(false) {

    for (size_t i = 0; i < threads; ++i) {
        workers.emplace_back([this]() {

            Logger::log(LogLevel::DEBUG, "WORKER THREAD STARTED");

            while (!stop.load()) {

                Logger::log(LogLevel::ERROR, "WORKER WAITING FOR TASK");

                try {
                    auto task = taskQueue.pop();

                    Logger::log(LogLevel::ERROR, "WORKER GOT TASK");

                    task();

                } catch (...) {
                    Logger::log(LogLevel::ERROR, "Exception in worker thread");
                }
            }
        });
    }

    Logger::log(LogLevel::INFO,
        "ThreadPool initialized with " + std::to_string(threads) + " threads");
}

ThreadPool::~ThreadPool() {
    stop = true;

    for (size_t i = 0; i < workers.size(); ++i) {
        taskQueue.push([] {});
    }

    for (auto& t : workers) {
        if (t.joinable())
            t.join();
    }
}

void ThreadPool::enqueue(std::function<void()> task) {
    Logger::log(LogLevel::ERROR, "TASK ENQUEUED");
    taskQueue.push(std::move(task));
}