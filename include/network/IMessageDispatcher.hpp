#pragma once
#include <string>

class IMessageDispatcher {
public:
    virtual ~IMessageDispatcher() = default;
    virtual void publish(int sender, const std::string& message) = 0;
};
