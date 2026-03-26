#pragma once
#include "system/ClientRegistry.hpp"
#include "system/EventBus.hpp"

class ClientSession {
public:
    static void handle(int clientSocket,
                       ClientRegistry& registry,
                       EventBus& bus);
};