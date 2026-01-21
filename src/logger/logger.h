#pragma once

#include <string>

namespace flashpack {

class Logger {
public:
    enum class Level { SILENT, ERROR, WARN, INFO, DEBUG };

    explicit Logger(Level level = Level::INFO);

    void set_level(Level level);
    Level get_level() const;

    void error(const std::string& message);
    void warn(const std::string& message);
    void info(const std::string& message);
    void debug(const std::string& message);

private:
    Level level_;

    void log(Level msg_level, const std::string& prefix, const std::string& message);
};

}
