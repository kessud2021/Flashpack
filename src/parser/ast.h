#pragma once

#include <string>
#include <vector>
#include <memory>

namespace flashpack {

struct ImportSpecifier {
    std::string local_name;
    std::string imported_name;
};

struct ImportDeclaration {
    std::string source;
    std::vector<ImportSpecifier> specifiers;
    bool is_default;
    bool is_namespace;
    bool is_side_effect;
};

struct ExportSpecifier {
    std::string local_name;
    std::string exported_name;
};

struct ExportDeclaration {
    std::string type;
    std::vector<ExportSpecifier> specifiers;
    std::string default_export;
    bool has_default;
    std::string source;
    bool has_source;
};

struct ASTNode {
    std::vector<ImportDeclaration> imports;
    std::vector<ExportDeclaration> exports;
};

}
