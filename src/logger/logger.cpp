#include "logger.h"
#include <iostream>

namespace flashpack {

Logger::Logger(Level level) : level_(level) {}

void Logger::set_level(Level level) {
    level_ = level;
}

Logger::Level Logger::get_level() const {
    return level_;
}

void Logger::log(Level msg_level, const std::string& prefix, const std::string& message) {
    if (msg_level > level_) return;

    std::string output = prefix + message;
    if (msg_level == Level::ERROR) {
        std::cerr << output << std::endl;
    } else {
        std::cout << output << std::endl;
    }
}

void Logger::error(const std::string& message) {
    log(Level::ERROR, "[ERROR] ", message);
}

void Logger::warn(const std::string& message) {
    log(Level::WARN, "[WARN] ", message);
}

void Logger::info(const std::string& message) {
    log(Level::INFO, "[INFO] ", message);
}

void Logger::debug(const std::string& message) {
    log(Level::DEBUG, "[DEBUG] ", message);
}

}
