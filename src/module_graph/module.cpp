#include "module.h"

namespace flashpack {

Module::Module(const std::string& id, const std::string& absolute_path)
    : id_(id), path_(absolute_path), visited_(false), in_progress_(false) {}

const std::string& Module::id() const {
    return id_;
}

const std::string& Module::path() const {
    return path_;
}

void Module::set_source(const std::string& source) {
    source_ = source;
}

const std::string& Module::source() const {
    return source_;
}

void Module::set_transformed_source(const std::string& source) {
    transformed_source_ = source;
}

const std::string& Module::transformed_source() const {
    return transformed_source_;
}

void Module::add_dependency(const std::string& module_id) {
    dependencies_.push_back(module_id);
}

const std::vector<std::string>& Module::dependencies() const {
    return dependencies_;
}

void Module::mark_visited() {
    visited_ = true;
}

bool Module::is_visited() const {
    return visited_;
}

void Module::mark_in_progress() {
    in_progress_ = true;
}

bool Module::is_in_progress() const {
    return in_progress_;
}

}
