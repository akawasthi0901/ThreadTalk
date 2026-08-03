#pragma once

class ISession {
public:
    virtual ~ISession() = default;
    virtual void start() = 0;
};
