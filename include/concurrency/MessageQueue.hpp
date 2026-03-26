#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>

/*
 * Thread-safe queue using producer-consumer model
 * Used by ThreadPool for task scheduling
 */
template<typename T>
class MessageQueue {
private:
    std::queue<T> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;

public:
    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mtx_);
            queue_.push(std::move(value));
        }
        cv_.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mtx_);

        cv_.wait(lock, [this]() {
            return !queue_.empty();
        });

        T value = std::move(queue_.front());
        queue_.pop();
        return value;
    }
};