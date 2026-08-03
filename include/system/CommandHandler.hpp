#pragma once
#include "ClientRegistry.hpp"
#include "ICommand.hpp"
#include <string>
#include <memory>
#include <unordered_map>

class CommandHandler {
public:
    CommandHandler();
    bool handle(int clientSocket,
                const std::string& message,
                ClientRegistry& registry) const;

private:
    std::unordered_map<std::string, std::unique_ptr<ICommand>> commands;
};