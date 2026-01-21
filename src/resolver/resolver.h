#pragma once

#include <string>
#include <filesystem>
#include <unordered_map>
#include <unordered_set>

namespace fs = std::filesystem;

namespace flashpack {

class Resolver {
public:
    Resolver();

    std::string resolve(const std::string& module_path, const std::string& from_dir);

    std::string normalize_path(const std::string& path);

    std::string canonical_path(const std::string& path);

    bool file_exists(const std::string& path);

private:
    std::unordered_map<std::string, std::string> cache_;

    std::string try_extensions(const std::string& base_path);
    std::string resolve_relative(const std::string& module_path, const std::string& from_dir);
};

}
