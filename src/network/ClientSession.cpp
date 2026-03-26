#include "network/ClientSession.hpp"
#include "system/CommandHandler.hpp"
#include "system/ClientRegistry.hpp"
#include "core/Logger.hpp"
#include <algorithm>
#include <unistd.h>
#include <cstring>

ClientSession::ClientSession(int socket)
    : clientSocket(socket) {}

void ClientSession::start() {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));

        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0) {
            Logger::log(LogLevel::INFO, "Client disconnected");
            close(clientSocket);
            break;
        }

        std::string message(buffer);

        // 🔥 REMOVE newline / carriage return (VERY IMPORTANT)
        message.erase(std::remove(message.begin(), message.end(), '\n'), message.end());
        message.erase(std::remove(message.begin(), message.end(), '\r'), message.end());

        std::string username = ClientRegistry::getInstance().getUsername(clientSocket);

        Logger::log(LogLevel::DEBUG, "Received from " + username + ": " + message);

        // 🔥 COMMAND CHECK
        if (!message.empty() && message[0] == '/') {
            Logger::log(LogLevel::INFO, "Command detected: " + message);

            CommandHandler::getInstance().handleCommand(message, clientSocket);
        }
        else {
            Logger::log(LogLevel::DEBUG, "Publishing message from " + username);

            std::string formatted = username + ": " + message;

            ClientRegistry::getInstance().broadcast(
                formatted,
                clientSocket
            );
        }
    }
}