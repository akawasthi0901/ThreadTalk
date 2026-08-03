#include "network/Server.hpp"
#include "network/ClientSessionFactory.hpp"
#include "system/ClientRegistry.hpp"
#include "system/CommandHandler.hpp"
#include "system/EventBus.hpp"
#include "core/Logger.hpp"
#include <memory>

int main() {
    Logger::setLevel(LogLevel::DEBUG);
    Logger::log(LogLevel::INFO, "ThreadTalk chat server starting...");

    ClientRegistry registry;
    EventBus eventBus;
    CommandHandler commandHandler;
    auto sessionFactory = std::make_unique<ClientSessionFactory>(registry, eventBus, commandHandler);

    Server server(8080, 4, std::move(sessionFactory));
    server.start();

    return 0;
}

