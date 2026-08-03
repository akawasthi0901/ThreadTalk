#include "system/CommandHandler.hpp"
#include "system/ICommand.hpp"
#include "network/ISocket.hpp"
#include "core/Logger.hpp"
#include <sstream>
#include <utility>

namespace {

class NameCommand : public ICommand {
public:
    const std::string& name() const override {
        static const std::string commandName = "/name";
        return commandName;
    }

    bool matches(const std::string& message) const override {
        return message.rfind("/name ", 0) == 0 || message.rfind("/nick ", 0) == 0 || message.rfind("/login ", 0) == 0;
    }

    bool execute(int clientSocket,
                 const std::string& message,
                 ClientRegistry& registry) override {
        auto socket = registry.getSocket(clientSocket);
        if (!socket || !socket->isValid()) {
            return false;
        }

        auto pos = message.find(' ');
        std::string newName = pos == std::string::npos ? "" : message.substr(pos + 1);
        if (newName.empty()) {
            socket->send("Usage: /name <nickname>\r\n", 25);
            return true;
        }

        if (registry.getSocketByName(newName) != nullptr && registry.getUsername(clientSocket) != newName) {
            socket->send("That name is already taken.\r\n", 32);
            return true;
        }

        registry.setName(clientSocket, newName);
        std::string response = "Name changed to " + newName + "\r\n";
        socket->send(response.c_str(), response.size());
        return true;
    }
};

class UsersCommand : public ICommand {
public:
    const std::string& name() const override {
        static const std::string commandName = "/users";
        return commandName;
    }

    bool matches(const std::string& message) const override {
        return message == "/users";
    }

    bool execute(int clientSocket,
                 const std::string& message,
                 ClientRegistry& registry) override {
        auto users = registry.getAll();
        std::shared_ptr<ISocket> socket = registry.getSocket(clientSocket);
        if (!socket || !socket->isValid()) {
            return false;
        }

        std::string response = "Users:\r\n";
        for (auto& [sock, name] : users) {
            response += name + "\r\n";
        }
        response += "\r\n";
        socket->send(response.c_str(), response.size());
        return true;
    }
};

class MsgCommand : public ICommand {
public:
    const std::string& name() const override {
        static const std::string commandName = "/msg";
        return commandName;
    }

    bool matches(const std::string& message) const override {
        return message.rfind("/msg ", 0) == 0;
    }

    bool execute(int clientSocket,
                 const std::string& message,
                 ClientRegistry& registry) override {
        auto senderSocket = registry.getSocket(clientSocket);
        if (!senderSocket || !senderSocket->isValid()) {
            return false;
        }

        auto firstSpace = message.find(' ');
        auto secondSpace = message.find(' ', firstSpace + 1);
        if (firstSpace == std::string::npos || secondSpace == std::string::npos) {
            senderSocket->send("Usage: /msg <user> <message>\r\n", 31);
            return true;
        }

        std::string recipientName = message.substr(firstSpace + 1, secondSpace - firstSpace - 1);
        std::string payload = message.substr(secondSpace + 1);
        auto recipientSocket = registry.getSocketByName(recipientName);
        if (!recipientSocket || !recipientSocket->isValid()) {
            senderSocket->send("User not found.\r\n", 18);
            return true;
        }

        std::string senderName = registry.getUsername(clientSocket);
        std::string directMessage = "[DM from " + senderName + "] " + payload + "\r\n";
        recipientSocket->send(directMessage.c_str(), directMessage.size());
        senderSocket->send(directMessage.c_str(), directMessage.size());
        return true;
    }
};

class QuitCommand : public ICommand {
public:
    const std::string& name() const override {
        static const std::string commandName = "/quit";
        return commandName;
    }

    bool matches(const std::string& message) const override {
        return message == "/quit";
    }

    bool execute(int clientSocket,
                 const std::string& message,
                 ClientRegistry& registry) override {
        auto socket = registry.getSocket(clientSocket);
        if (socket && socket->isValid()) {
            socket->send("Goodbye!\r\n", 10);
        }
        return true;
    }
};

} // namespace

CommandHandler::CommandHandler() {
    commands["/name"] = std::make_unique<NameCommand>();
    commands["/users"] = std::make_unique<UsersCommand>();
    commands["/msg"] = std::make_unique<MsgCommand>();
    commands["/quit"] = std::make_unique<QuitCommand>();
}

bool CommandHandler::handle(int clientSocket,
                            const std::string& message,
                            ClientRegistry& registry) const {
    for (const auto& [name, command] : commands) {
        if (command->matches(message)) {
            return command->execute(clientSocket, message, registry);
        }
    }
    return false;
}
