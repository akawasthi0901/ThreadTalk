#pragma once
#include "network/ISocket.hpp"
#include <unordered_map>
#include <mutex>
#include <string>
#include <memory>

class ClientRegistry {
public:
    struct ClientInfo {
        std::string name;
        std::shared_ptr<ISocket> socket;
    };

private:
    std::unordered_map<int, ClientInfo> clients;
    std::mutex mtx;

public:
    void add(std::shared_ptr<ISocket> socket, const std::string& name) {
        std::lock_guard<std::mutex> lock(mtx);
        clients[socket->nativeHandle()] = ClientInfo{name, socket};
    }

    void remove(int socket) {
        std::lock_guard<std::mutex> lock(mtx);
        clients.erase(socket);
    }

    std::unordered_map<int, std::string> getAll() {
        std::lock_guard<std::mutex> lock(mtx);
        std::unordered_map<int, std::string> result;
        for (auto& [sock, info] : clients) {
            result[sock] = info.name;
        }
        return result;
    }

    std::string getUsername(int socket) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = clients.find(socket);
        return it != clients.end() ? it->second.name : std::string();
    }

    bool setName(int socket, const std::string& name) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = clients.find(socket);
        if (it == clients.end()) {
            return false;
        }
        it->second.name = name;
        return true;
    }

    std::shared_ptr<ISocket> getSocket(int socket) {
        std::lock_guard<std::mutex> lock(mtx);
        auto it = clients.find(socket);
        return it != clients.end() ? it->second.socket : nullptr;
    }

    std::shared_ptr<ISocket> getSocketByName(const std::string& name) {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto& [sock, info] : clients) {
            if (info.name == name) {
                return info.socket;
            }
        }
        return nullptr;
    }

    void broadcast(const std::string& message, int excludeSocket = -1) {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto& [sock, info] : clients) {
            if (sock == excludeSocket) {
                continue;
            }
            if (info.socket && info.socket->isValid()) {
                info.socket->send(message.c_str(), message.size());
            }
        }
    }
};