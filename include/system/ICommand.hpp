#pragma once
#include <string>
#include "ClientRegistry.hpp"

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual const std::string& name() const = 0;
    virtual bool matches(const std::string& message) const = 0;
    virtual bool execute(int clientSocket,
                         const std::string& message,
                         ClientRegistry& registry) = 0;
};
