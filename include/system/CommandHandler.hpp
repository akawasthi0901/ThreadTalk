#pragma once
#include "ClientRegistry.hpp"
#include <string>

class CommandHandler {
public:
    static bool handle(int clientSocket,
                       const std::string& msg,
                       ClientRegistry& registry);
};