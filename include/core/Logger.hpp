#pragma once
#include <iostream>
#include <mutex>
#include <string>
#include <chrono>

enum class LogLevel {
    DEBUG,
    INFO,
    ERROR
};

class Logger {
private:
    static std::mutex mtx;
    static LogLevel currentLevel;

    static std::string levelToString(LogLevel level) {
        switch (level) {
            case LogLevel::DEBUG: return "DEBUG";
            case LogLevel::INFO:  return "INFO";
            case LogLevel::ERROR: return "ERROR";
        }
        return "UNKNOWN";
    }

public:
    static void setLevel(LogLevel level) {
        currentLevel = level;
    }

    static void log(LogLevel level, const std::string& msg) {
        if (level < currentLevel) return;

        std::lock_guard<std::mutex> lock(mtx);

        auto now = std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now());

        std::cout << "[" << levelToString(level) << "] "
                  << std::ctime(&now)
                  << " -> " << msg << std::endl;
    }
};