#pragma once
#include "ISession.hpp"
#include "ISocket.hpp"
#include <memory>

class ISessionFactory {
public:
    virtual ~ISessionFactory() = default;
    virtual std::unique_ptr<ISession> createSession(std::shared_ptr<ISocket> socket) = 0;
};
