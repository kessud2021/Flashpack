#include "bundler.h"
#include "../scanner/scanner.h"
#include "../logger/logger.h"
#include "../error/error.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iostream>
#include <algorithm>

namespace fs = std::filesystem;

namespace flashpack {

Bundler::Bundler() : next_module_id_(0) {}

int Bundler::get_module_id(const std::string& module_path) {
    if (module_id_map_.find(module_path) == module_id_map_.end()) {
        module_id_map_[module_path] = next_module_id_++;
    }
    return module_id_map_[module_path];
}

std::string Bundler::generate_require_call(const std::string& dependency_path,
                                          const ModuleGraph&) {
    int module_id = get_module_id(dependency_path);
    return "require(" + std::to_string(module_id) + ")";
}

std::string Bundler::transform_import(const ImportDeclaration& import,
                                     const std::string& from_path, const ModuleGraph& graph) {
    std::string result;

    if (import.is_side_effect) {
        return generate_require_call(from_path, graph) + ";";
    }

    if (import.is_namespace) {
        for (const auto& spec : import.specifiers) {
            if (spec.imported_name == "*") {
                result += "const " + spec.local_name + " = " +
                         generate_require_call(from_path, graph) + ";";
            }
        }
    } else if (import.is_default) {
        if (!import.specifiers.empty()) {
            result += "const " + import.specifiers[0].local_name + " = " +
                     generate_require_call(from_path, graph) + ".default;";
        }
    } else {
        result += "const { ";
        for (size_t i = 0; i < import.specifiers.size(); ++i) {
            if (i > 0) result += ", ";
            const auto& spec = import.specifiers[i];
            if (spec.imported_name != spec.local_name) {
                result += spec.imported_name + ": " + spec.local_name;
            } else {
                result += spec.local_name;
            }
        }
        result += " } = " + generate_require_call(from_path, graph) + ";";
    }

    return result;
}

std::string Bundler::transform_export(const ExportDeclaration& exp,
                                     const std::string&) {
    std::string result;

    if (exp.has_default) {
        result = "exports.default = " + exp.default_export + ";";
    } else if (!exp.specifiers.empty()) {
        for (const auto& spec : exp.specifiers) {
            if (spec.exported_name == "*") {
                result += "Object.assign(exports, " + generate_require_call(spec.local_name, ModuleGraph()) + ");";
            } else {
                result += "exports." + spec.exported_name + " = " + spec.local_name + ";";
            }
        }
    }

    return result;
}

std::string Bundler::transform_module(std::shared_ptr<Module> module, const std::string& id_str,
                                      const ModuleGraph& graph) {
    std::string source = module->source();
    Parser parser(source);
    ASTNode ast = parser.parse();

    Scanner scanner(source);
    std::vector<Token> tokens = scanner.scan();

    std::string transformed;
    std::unordered_map<int, std::string> replacements;

    for (const auto& import : ast.imports) {
        std::string resolved;
        try {
            Resolver resolver;
            resolved = resolver.canonical_path(
                resolver.resolve(import.source, fs::path(module->path()).parent_path().string()));
        } catch (...) {
            throw_resolve_error(import.source);
        }

        std::string replacement = transform_import(import, resolved, graph);
        replacements[0] = replacement;
    }

    transformed = source;

    for (size_t i = 0; i < ast.imports.size(); ++i) {
        size_t pos = 0;
        std::string import_keyword = "import ";
        while ((pos = transformed.find(import_keyword, pos)) != std::string::npos) {
            size_t end = transformed.find(';', pos);
            if (end != std::string::npos) {
                transformed.replace(pos, end - pos + 1, "");
                break;
            }
            pos++;
        }
    }

    for (const auto& exp : ast.exports) {
        std::string replacement = transform_export(exp, id_str);
        if (!replacement.empty()) {
            size_t pos = transformed.find("export ");
            if (pos != std::string::npos) {
                size_t end = transformed.find(';', pos);
                if (end != std::string::npos) {
                    transformed.replace(pos, end - pos + 1, replacement);
                } else {
                    end = transformed.find('\n', pos);
                    if (end != std::string::npos) {
                        transformed.replace(pos, end - pos, replacement);
                    }
                }
            }
        }
    }

    return transformed;
}

std::string Bundler::generate_runtime_wrapper(const ModuleGraph& graph,
                                             const std::string& entry_id) {
    std::ostringstream output;

    output << "(function() {\n";
    output << "  var modules = {};\n";
    output << "  var cache = {};\n\n";

    output << "  function require(id) {\n";
    output << "    if (cache[id]) return cache[id].exports;\n";
    output << "    var m = cache[id] = { exports: {} };\n";
    output << "    modules[id](require, m, m.exports);\n";
    output << "    return m.exports;\n";
    output << "  }\n\n";

    for (const auto& [path, module] : graph.modules()) {
        int module_id = get_module_id(path);
        std::string transformed = transform_module(module, std::to_string(module_id), graph);

        output << "  modules[" << module_id << "] = function(require, module, exports) {\n";
        output << "    " << transformed << "\n";
        output << "  };\n\n";
    }

    int entry_module_id = get_module_id(entry_id);
    output << "  require(" << entry_module_id << ");\n";
    output << "})();\n";

    return output.str();
}

void Bundler::bundle(const std::string& entry_path, const std::string& output_path,
                    bool minify, bool sourcemap, bool verbose) {
    Logger logger(verbose ? Logger::Level::DEBUG : Logger::Level::INFO);

    try {
        logger.info("Building module graph...");
        ModuleGraph graph;
        graph.add_entry(entry_path);
        graph.build();

        logger.info("Module graph built successfully");

        Resolver resolver;
        std::string entry_canonical = resolver.canonical_path(
            resolver.resolve(entry_path, "."));

        std::string bundle_content = generate_runtime_wrapper(graph, entry_canonical);

        if (minify) {
            logger.info("Minifying bundle...");
            Minifier minifier;
            bundle_content = minifier.minify(bundle_content, sourcemap);
        }

        fs::path output_dir = fs::path(output_path).parent_path();
        if (!output_dir.empty() && output_dir.string() != ".") {
            fs::create_directories(output_dir);
        }

        std::ofstream output_file(output_path);
        if (!output_file.is_open()) {
            throw_error("Cannot write to output file: " + output_path);
        }

        if (sourcemap) {
            output_file << bundle_content << "\n//# sourceMappingURL=bundle.js.map";
        } else {
            output_file << bundle_content;
        }
        output_file.close();

        logger.info("Bundle written to: " + output_path);

        if (sourcemap) {
            std::string map_path = output_path + ".map";
            SourceMap source_map;

            for (const auto& [path, module] : graph.modules()) {
                source_map.add_source(path);
            }

            std::ofstream map_file(map_path);
            if (map_file.is_open()) {
                map_file << source_map.generate_json();
                map_file.close();
                logger.info("Source map written to: " + map_path);
            }
        }

    } catch (const Error& e) {
        logger.error(e.what());
        throw;
    }
}

void Bundler::print_module_graph(const ModuleGraph& graph) {
    std::cout << "Module Graph:\n";
    for (const auto& [id, module] : graph.modules()) {
        std::cout << "  " << id << "\n";
        for (const auto& dep : module->dependencies()) {
            std::cout << "    -> " << dep << "\n";
        }
    }
}

void Bundler::generate_graph(const std::string& entry_path, bool verbose) {
    Logger logger(verbose ? Logger::Level::DEBUG : Logger::Level::INFO);

    try {
        logger.info("Building module graph...");
        ModuleGraph graph;
        graph.add_entry(entry_path);
        graph.build();

        print_module_graph(graph);

    } catch (const Error& e) {
        logger.error(e.what());
        throw;
    }
}

}
