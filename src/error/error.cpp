#include "error.h"
#include <iostream>

namespace flashpack {

Error::Error(const std::string& message, Level level)
    : std::runtime_error(message), level_(level) {}

Error::~Error() = default;

Error::Level Error::level() const { return level_; }

void throw_error(const std::string& message) {
    throw Error(message, Error::Level::ERROR);
}

void throw_parse_error(const std::string& file, int line, const std::string& message) {
    throw Error(file + ":" + std::to_string(line) + ": " + message, Error::Level::ERROR);
}

void throw_resolve_error(const std::string& module_path) {
    throw Error("Cannot resolve module: " + module_path, Error::Level::ERROR);
}

void throw_circular_dependency(const std::string& module_path) {
    throw Error("Circular dependency detected: " + module_path, Error::Level::ERROR);
}

}
