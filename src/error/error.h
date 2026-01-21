#pragma once

#include <string>
#include <stdexcept>

namespace flashpack {

class Error : public std::runtime_error {
public:
    enum class Level { INFO, WARN, ERROR };

    Error(const std::string& message, Level level = Level::ERROR);
    ~Error() override;

    Level level() const;

private:
    Level level_;
};

void throw_error(const std::string& message);
void throw_parse_error(const std::string& file, int line, const std::string& message);
void throw_resolve_error(const std::string& module_path);
void throw_circular_dependency(const std::string& module_path);

}
