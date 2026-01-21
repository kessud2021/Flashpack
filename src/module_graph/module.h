#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_set>

namespace flashpack {

class Module {
public:
    Module(const std::string& id, const std::string& absolute_path);

    const std::string& id() const;
    const std::string& path() const;

    void set_source(const std::string& source);
    const std::string& source() const;

    void set_transformed_source(const std::string& source);
    const std::string& transformed_source() const;

    void add_dependency(const std::string& module_id);
    const std::vector<std::string>& dependencies() const;

    void mark_visited();
    bool is_visited() const;

    void mark_in_progress();
    bool is_in_progress() const;

private:
    std::string id_;
    std::string path_;
    std::string source_;
    std::string transformed_source_;
    std::vector<std::string> dependencies_;
    bool visited_;
    bool in_progress_;
};

}
