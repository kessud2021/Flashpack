#pragma once

#include "module.h"
#include "../resolver/resolver.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <memory>

namespace flashpack {

class ModuleGraph {
public:
    ModuleGraph();

    void add_entry(const std::string& entry_path);

    std::shared_ptr<Module> get_module(const std::string& id) const;
    std::shared_ptr<Module> get_or_create_module(const std::string& id, const std::string& path);

    const std::unordered_map<std::string, std::shared_ptr<Module>>& modules() const;

    std::vector<std::string> topological_sort();

    void build();

private:
    std::unordered_map<std::string, std::shared_ptr<Module>> modules_;
    Resolver resolver_;
    std::string entry_path_;

    void load_module(const std::string& id);
    void load_dependencies(std::shared_ptr<Module> module);

    void dfs_topo(const std::string& id, std::unordered_set<std::string>& visited,
                  std::vector<std::string>& result);
};

}
