#pragma once

#include "../module_graph/module_graph.h"
#include "../parser/parser.h"
#include "minifier.h"
#include "sourcemap.h"
#include <string>
#include <unordered_map>

namespace flashpack {

class Bundler {
public:
    Bundler();

    void bundle(const std::string& entry_path, const std::string& output_path,
               bool minify = true, bool sourcemap = true, bool verbose = false);

    void generate_graph(const std::string& entry_path, bool verbose = false);

private:
    std::unordered_map<std::string, int> module_id_map_;
    int next_module_id_;

    std::string transform_module(std::shared_ptr<Module> module, const std::string& id_str,
                                const ModuleGraph& graph);

    std::string generate_require_call(const std::string& dependency_path,
                                     const ModuleGraph& graph);

    std::string transform_import(const ImportDeclaration& import, const std::string& from_path,
                                const ModuleGraph& graph);

    std::string transform_export(const ExportDeclaration& exp, const std::string& module_id);

    int get_module_id(const std::string& module_path);

    std::string generate_runtime_wrapper(const ModuleGraph& graph, const std::string& entry_id);

    void print_module_graph(const ModuleGraph& graph);
};

}
