#include "resolver.h"
#include "../error/error.h"
#include <algorithm>
#include <sstream>
#include <vector>

namespace flashpack {

Resolver::Resolver() {}

bool Resolver::file_exists(const std::string& path) {
    return fs::exists(path) && fs::is_regular_file(path);
}

std::string Resolver::try_extensions(const std::string& base_path) {
    if (file_exists(base_path)) {
        return base_path;
    }

    std::string with_js = base_path + ".js";
    if (file_exists(with_js)) {
        return with_js;
    }

    std::string with_mjs = base_path + ".mjs";
    if (file_exists(with_mjs)) {
        return with_mjs;
    }

    return "";
}

std::string Resolver::normalize_path(const std::string& path) {
    std::string result = path;

    std::replace(result.begin(), result.end(), '\\', '/');

    size_t pos = 0;
    while ((pos = result.find("//", pos)) != std::string::npos) {
        result.erase(pos, 1);
    }

    std::vector<std::string> parts;
    std::istringstream iss(result);
    std::string part;
    while (std::getline(iss, part, '/')) {
        if (part.empty() || part == ".") {
            continue;
        } else if (part == "..") {
            if (!parts.empty()) {
                parts.pop_back();
            }
        } else {
            parts.push_back(part);
        }
    }

    std::string normalized;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) normalized += "/";
        normalized += parts[i];
    }

    if (!normalized.empty() && path[0] == '/') {
        normalized = "/" + normalized;
    }

    return normalized;
}

std::string Resolver::canonical_path(const std::string& path) {
    try {
        fs::path p(path);
        if (!p.is_absolute()) {
            p = fs::absolute(p);
        }
        p = fs::canonical(p);
        std::string result = p.string();
        std::replace(result.begin(), result.end(), '\\', '/');
        return result;
    } catch (...) {
        return normalize_path(path);
    }
}

std::string Resolver::resolve_relative(const std::string& module_path, const std::string& from_dir) {
    fs::path from(from_dir);
    fs::path module(module_path);

    if (!from.is_absolute()) {
        from = fs::absolute(from);
    }

    fs::path resolved = from / module;

    try {
        resolved = fs::canonical(resolved);
    } catch (...) {
    }

    std::string result = resolved.string();
    std::replace(result.begin(), result.end(), '\\', '/');
    return result;
}

std::string Resolver::resolve(const std::string& module_path, const std::string& from_dir) {
    std::string cache_key = module_path + "|" + from_dir;
    auto it = cache_.find(cache_key);
    if (it != cache_.end()) {
        return it->second;
    }

    std::string result;

    if (module_path.substr(0, 2) == "./" || module_path.substr(0, 3) == "../" ||
        (module_path.size() > 1 && module_path[0] == '.' && module_path[1] == '.')) {
        std::string normalized = normalize_path(module_path);
        result = resolve_relative(normalized, from_dir);
    } else {
        result = resolve_relative(module_path, from_dir);
    }

    std::string with_ext = try_extensions(result);
    if (!with_ext.empty()) {
        cache_[cache_key] = canonical_path(with_ext);
        return canonical_path(with_ext);
    }

    throw_resolve_error(module_path);
    return "";
}

}
