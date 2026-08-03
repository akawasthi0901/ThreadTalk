#pragma once
#include "network/ISession.hpp"
#include "network/ISocket.hpp"
#include "network/IMessageDispatcher.hpp"
#include "system/ClientRegistry.hpp"
#include "system/CommandHandler.hpp"
#include <memory>

class ClientSession : public ISession {
public:
    ClientSession(std::shared_ptr<ISocket> socket,
                  ClientRegistry& registry,
                  IMessageDispatcher& dispatcher,
                  CommandHandler& commandHandler);

    void start() override;

private:
    std::shared_ptr<ISocket> socket;
    ClientRegistry& registry;
    IMessageDispatcher& dispatcher;
    CommandHandler& commandHandler;
};