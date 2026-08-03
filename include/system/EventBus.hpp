#pragma once
#include "network/IMessageDispatcher.hpp"
#include <vector>
#include <functional>
#include <mutex>

class EventBus : public IMessageDispatcher {
private:
    std::vector<std::function<void(int, const std::string&)>> listeners;
    std::mutex mtx;

public:
    void subscribe(std::function<void(int, const std::string&)> listener) {
        std::lock_guard<std::mutex> lock(mtx);
        listeners.push_back(std::move(listener));
    }

    void publish(int sender, const std::string& msg) override {
        std::vector<std::function<void(int, const std::string&)>> currentListeners;
        {
            std::lock_guard<std::mutex> lock(mtx);
            currentListeners = listeners;
        }

        for (auto& listener : currentListeners) {
            listener(sender, msg);
        }
    }
};