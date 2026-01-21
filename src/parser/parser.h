#pragma once

#include "ast.h"
#include "../scanner/scanner.h"
#include <vector>
#include <memory>

namespace flashpack {

class Parser {
public:
    explicit Parser(const std::string& source);

    ASTNode parse();

private:
    std::vector<Token> tokens_;
    size_t pos_;

    Token current_token();
    Token peek_token(size_t offset = 1);
    void advance();
    bool match(TokenType type);
    bool check(TokenType type);

    ImportDeclaration parse_import();
    void parse_import_specifiers(ImportDeclaration& import);
    void parse_named_imports(ImportDeclaration& import);

    ExportDeclaration parse_export();
    void parse_export_named(ExportDeclaration& exp);

    std::string extract_string_value(const std::string& str_token);
};

}
