#pragma once
#include <vector>
#include <functional>

class EventBus {
private:
    std::vector<std::function<void(int, const std::string&)>> listeners;

public:
    void subscribe(std::function<void(int, const std::string&)> listener) {
        listeners.push_back(listener);
    }

    void publish(int sender, const std::string& msg) {
        for (auto& listener : listeners) {
            listener(sender, msg);
        }
    }
};