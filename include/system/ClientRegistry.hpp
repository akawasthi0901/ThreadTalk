#pragma once
#include <unordered_map>
#include <mutex>
#include <string>

class ClientRegistry {
private:
    std::unordered_map<int, std::string> clients;
    std::mutex mtx;

public:
    void add(int socket, const std::string& name) {
        std::lock_guard<std::mutex> lock(mtx);
        clients[socket] = name;
    }

    void remove(int socket) {
        std::lock_guard<std::mutex> lock(mtx);
        clients.erase(socket);
    }

    std::unordered_map<int, std::string> getAll() {
        std::lock_guard<std::mutex> lock(mtx);
        return clients;
    }
};