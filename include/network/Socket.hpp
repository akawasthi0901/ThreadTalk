#pragma once
#include "ISocket.hpp"
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>

class Socket : public ISocket {
public:
    explicit Socket(int handle)
        : handle(handle) {}

    ~Socket() override {
        close();
    }

    int nativeHandle() const noexcept override {
        return handle;
    }

    ssize_t receive(char* buffer, size_t size) override {
        if (!isValid()) return -1;
        return ::recv(handle, buffer, size, 0);
    }

    ssize_t send(const char* data, size_t size) override {
        if (!isValid()) return -1;
        size_t totalSent = 0;

        while (totalSent < size) {
            ssize_t sent = ::send(handle, data + totalSent, size - totalSent, 0);
            if (sent <= 0) {
                return sent;
            }
            totalSent += static_cast<size_t>(sent);
        }

        return static_cast<ssize_t>(totalSent);
    }

    void close() noexcept override {
        if (handle >= 0) {
            ::shutdown(handle, SHUT_RDWR);
            ::close(handle);
            handle = -1;
        }
    }

    bool isValid() const noexcept override {
        return handle >= 0;
    }

private:
    int handle;
};
