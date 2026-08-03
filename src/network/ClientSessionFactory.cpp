#include "network/ClientSessionFactory.hpp"
#include "network/ClientSession.hpp"
#include "network/Socket.hpp"
#include "core/Logger.hpp"
#include <string>

ClientSessionFactory::ClientSessionFactory(ClientRegistry& registry,
                                           IMessageDispatcher& dispatcher,
                                           CommandHandler& commandHandler)
    : registry(registry)
    , dispatcher(dispatcher)
    , commandHandler(commandHandler)
    , clientCounter(0) {}

std::unique_ptr<ISession> ClientSessionFactory::createSession(std::shared_ptr<ISocket> socket) {
    clientCounter++;
    std::string clientName = "Client" + std::to_string(clientCounter);
    registry.add(socket, clientName);

    std::string welcome = "Welcome " + clientName + "! Send /name <nickname> to join the chat.\r\n";
    socket->send(welcome.c_str(), welcome.size());

    Logger::log(LogLevel::INFO, clientName + " connected");

    return std::make_unique<ClientSession>(socket, registry, dispatcher, commandHandler);
}
