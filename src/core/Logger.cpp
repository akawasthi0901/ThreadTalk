#include "core/Logger.hpp"

std::mutex Logger::mtx;
LogLevel Logger::currentLevel = LogLevel::DEBUG;