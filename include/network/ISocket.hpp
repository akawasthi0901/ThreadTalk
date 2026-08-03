#pragma once
#include <cstddef>
#include <sys/types.h>

class ISocket {
public:
    virtual ~ISocket() = default;
    virtual int nativeHandle() const noexcept = 0;
    virtual ssize_t receive(char* buffer, size_t size) = 0;
    virtual ssize_t send(const char* data, size_t size) = 0;
    virtual void close() noexcept = 0;
    virtual bool isValid() const noexcept = 0;
};
