#include "system/CommandHandler.hpp"
#include "core/Logger.hpp"

#include <sys/socket.h>
#include <unistd.h>

bool CommandHandler::handle(int clientSocket,
                            const std::string& msg,
                            ClientRegistry& registry) {

    if (msg == "/users") {
        auto users = registry.getAll();

        std::string response = "Users:\r\n";

        for (auto& [sock, name] : users) {
            response += name + "\r\n";
        }

        response += "\r\n";

        send(clientSocket, response.c_str(), response.size(), 0);
        return true;
    }

    if (msg.rfind("/msg ", 0) == 0) {
        std::string response = "Private messaging not implemented yet\r\n";
        send(clientSocket, response.c_str(), response.size(), 0);
        return true;
    }

    return false;
}