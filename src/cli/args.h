#pragma once

#include <string>
#include <vector>
#include <map>
#include <optional>

namespace flashpack {

class Arguments {
public:
    Arguments() = default;

    void parse(int argc, char* argv[]);

    std::string command() const;
    std::optional<std::string> get(const std::string& flag) const;
    bool has(const std::string& flag) const;
    std::vector<std::string> positional() const;

private:
    std::string command_;
    std::map<std::string, std::string> flags_;
    std::vector<std::string> positional_;
};

}
