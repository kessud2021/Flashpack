#include "module_graph.h"
#include "../parser/parser.h"
#include "../error/error.h"
#include <fstream>
#include <sstream>
#include <filesystem>

namespace fs = std::filesystem;

namespace flashpack {

ModuleGraph::ModuleGraph() {}

void ModuleGraph::add_entry(const std::string& entry_path) {
    entry_path_ = entry_path;
}

std::shared_ptr<Module> ModuleGraph::get_module(const std::string& id) const {
    auto it = modules_.find(id);
    if (it != modules_.end()) {
        return it->second;
    }
    return nullptr;
}

std::shared_ptr<Module> ModuleGraph::get_or_create_module(const std::string& id,
                                                           const std::string& path) {
    auto existing = get_module(id);
    if (existing) {
        return existing;
    }

    auto module = std::make_shared<Module>(id, path);
    modules_[id] = module;
    return module;
}

const std::unordered_map<std::string, std::shared_ptr<Module>>& ModuleGraph::modules() const {
    return modules_;
}

void ModuleGraph::load_module(const std::string& id) {
    auto module = get_module(id);
    if (!module) {
        return;
    }

    if (module->is_visited()) {
        return;
    }

    if (module->is_in_progress()) {
        throw_circular_dependency(id);
    }

    module->mark_in_progress();

    std::ifstream file(module->path());
    if (!file.is_open()) {
        throw_error("Cannot read file: " + module->path());
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();
    module->set_source(source);

    Parser parser(source);
    ASTNode ast = parser.parse();

    for (const auto& import : ast.imports) {
        try {
            std::string resolved = resolver_.resolve(import.source, fs::path(module->path()).parent_path().string());
            std::string canonical = resolver_.canonical_path(resolved);
            module->add_dependency(canonical);
        } catch (...) {
            throw_resolve_error(import.source);
        }
    }

    module->mark_visited();

    load_dependencies(module);
}

void ModuleGraph::load_dependencies(std::shared_ptr<Module> module) {
    for (const auto& dep_id : module->dependencies()) {
        auto dep = get_module(dep_id);
        if (dep) {
            load_module(dep_id);
        }
    }
}

void ModuleGraph::build() {
    try {
        std::string entry = resolver_.canonical_path(resolver_.resolve(entry_path_, "."));
        auto entry_module = get_or_create_module(entry, entry);
        load_module(entry);
    } catch (const Error& e) {
        throw;
    }
}

void ModuleGraph::dfs_topo(const std::string& id, std::unordered_set<std::string>& visited,
                           std::vector<std::string>& result) {
    if (visited.count(id)) {
        return;
    }

    visited.insert(id);

    auto module = get_module(id);
    if (module) {
        for (const auto& dep : module->dependencies()) {
            dfs_topo(dep, visited, result);
        }
    }

    result.push_back(id);
}

std::vector<std::string> ModuleGraph::topological_sort() {
    std::vector<std::string> result;
    std::unordered_set<std::string> visited;

    for (const auto& [id, module] : modules_) {
        dfs_topo(id, visited, result);
    }

    return result;
}

}
