#pragma once
#include "ISessionFactory.hpp"
#include "system/ClientRegistry.hpp"
#include "network/IMessageDispatcher.hpp"
#include "system/CommandHandler.hpp"
#include <memory>

class ClientSessionFactory : public ISessionFactory {
public:
    ClientSessionFactory(ClientRegistry& registry,
                         IMessageDispatcher& dispatcher,
                         CommandHandler& commandHandler);

    std::unique_ptr<ISession> createSession(std::shared_ptr<ISocket> socket) override;

private:
    ClientRegistry& registry;
    IMessageDispatcher& dispatcher;
    CommandHandler& commandHandler;
    int clientCounter = 0;
};
