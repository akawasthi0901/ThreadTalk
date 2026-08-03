#include "network/ClientSession.hpp"
#include "core/Logger.hpp"
#include <algorithm>
#include <cctype>
#include <cstring>

namespace {

std::string trim(const std::string& value) {
    auto isSpace = [](unsigned char ch) { return std::isspace(ch) != 0; };
    size_t start = 0;
    while (start < value.size() && isSpace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }
    size_t end = value.size();
    while (end > start && isSpace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }
    return value.substr(start, end - start);
}

} // namespace

ClientSession::ClientSession(std::shared_ptr<ISocket> socket,
                             ClientRegistry& registry,
                             IMessageDispatcher& dispatcher,
                             CommandHandler& commandHandler)
    : socket(std::move(socket))
    , registry(registry)
    , dispatcher(dispatcher)
    , commandHandler(commandHandler) {}

void ClientSession::start() {
    std::string pendingInput;
    bool authenticated = false;

    while (true) {
        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        ssize_t bytes = socket->receive(buffer, sizeof(buffer) - 1);

        if (bytes <= 0) {
            Logger::log(LogLevel::INFO, "Client disconnected");
            registry.remove(socket->nativeHandle());
            socket->close();
            break;
        }

        pendingInput.append(buffer, static_cast<size_t>(bytes));

        size_t newlinePos = 0;
        while ((newlinePos = pendingInput.find('\n')) != std::string::npos) {
            std::string message = pendingInput.substr(0, newlinePos);
            pendingInput.erase(0, newlinePos + 1);
            message.erase(std::remove(message.begin(), message.end(), '\r'), message.end());
            message = trim(message);

            if (message.empty()) {
                continue;
            }

            std::string username = registry.getUsername(socket->nativeHandle());
            Logger::log(LogLevel::DEBUG, "Received from " + username + ": " + message);

            if (!authenticated) {
                std::string proposedName = message;
                if (message.rfind("/name ", 0) == 0 || message.rfind("/login ", 0) == 0 || message.rfind("/nick ", 0) == 0) {
                    proposedName = trim(message.substr(message.find(' ') + 1));
                }

                if (proposedName.empty()) {
                    socket->send("Please choose a nickname with /name <nickname>.\r\n", 49);
                    continue;
                }

                if (registry.getSocketByName(proposedName) != nullptr) {
                    socket->send("That name is already taken.\r\n", 32);
                    continue;
                }

                registry.setName(socket->nativeHandle(), proposedName);
                authenticated = true;
                std::string welcome = "You are now known as " + proposedName + "\r\n";
                socket->send(welcome.c_str(), welcome.size());
                std::string joinMessage = proposedName + " joined the chat\r\n";
                registry.broadcast(joinMessage, socket->nativeHandle());
                continue;
            }

            if (!message.empty() && message[0] == '/') {
                Logger::log(LogLevel::INFO, "Command detected: " + message);
                if (!commandHandler.handle(socket->nativeHandle(), message, registry)) {
                    Logger::log(LogLevel::INFO, "Unknown command: " + message);
                }
                if (message == "/quit") {
                    break;
                }
            } else {
                Logger::log(LogLevel::DEBUG, "Publishing message from " + username);

                std::string formatted = username + ": " + message + "\r\n";
                dispatcher.publish(socket->nativeHandle(), formatted);
                registry.broadcast(formatted, socket->nativeHandle());
            }
        }

        if (!pendingInput.empty() && pendingInput.find('\n') == std::string::npos) {
            continue;
        }
    }

    registry.remove(socket->nativeHandle());
    socket->close();
}
