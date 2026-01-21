#include "parser.h"
#include "../error/error.h"

namespace flashpack {

Parser::Parser(const std::string& source) : pos_(0) {
    Scanner scanner(source);
    tokens_ = scanner.scan_for_imports_exports();
}

Token Parser::current_token() {
    if (pos_ >= tokens_.size()) {
        return Token{TokenType::END_OF_FILE, "", 0, 0};
    }
    return tokens_[pos_];
}

Token Parser::peek_token(size_t offset) {
    if (pos_ + offset >= tokens_.size()) {
        return Token{TokenType::END_OF_FILE, "", 0, 0};
    }
    return tokens_[pos_ + offset];
}

void Parser::advance() {
    if (pos_ < tokens_.size()) {
        pos_++;
    }
}

bool Parser::match(TokenType type) {
    if (check(type)) {
        advance();
        return true;
    }
    return false;
}

bool Parser::check(TokenType type) {
    return current_token().type == type;
}

std::string Parser::extract_string_value(const std::string& str_token) {
    if (str_token.empty()) return "";

    char quote = str_token[0];
    if ((quote == '\'' || quote == '"') && str_token.length() >= 2) {
        return str_token.substr(1, str_token.length() - 2);
    }

    return str_token;
}

ImportDeclaration Parser::parse_import() {
    ImportDeclaration import;
    import.is_default = false;
    import.is_namespace = false;
    import.is_side_effect = false;

    advance();

    if (match(TokenType::STRING)) {
        import.source = extract_string_value(tokens_[pos_ - 1].value);
        import.is_side_effect = true;
        return import;
    }

    if (check(TokenType::IDENTIFIER)) {
        import.is_default = true;
        ImportSpecifier spec;
        spec.imported_name = "default";
        spec.local_name = current_token().value;
        import.specifiers.push_back(spec);
        advance();

        if (match(TokenType::COMMA)) {
            if (check(TokenType::ASTERISK)) {
                advance();
                if (match(TokenType::AS)) {
                    import.is_namespace = true;
                    if (check(TokenType::IDENTIFIER)) {
                        spec.local_name = current_token().value;
                        import.specifiers.push_back(spec);
                        advance();
                    }
                }
            } else if (check(TokenType::LBRACE)) {
                advance();
                parse_named_imports(import);
                match(TokenType::RBRACE);
            }
        }
    } else if (match(TokenType::ASTERISK)) {
        import.is_namespace = true;
        if (match(TokenType::AS)) {
            if (check(TokenType::IDENTIFIER)) {
                ImportSpecifier spec;
                spec.imported_name = "*";
                spec.local_name = current_token().value;
                import.specifiers.push_back(spec);
                advance();
            }
        }
    } else if (match(TokenType::LBRACE)) {
        parse_named_imports(import);
        match(TokenType::RBRACE);
    }

    if (match(TokenType::FROM)) {
        if (check(TokenType::STRING)) {
            import.source = extract_string_value(current_token().value);
            advance();
        }
    }

    return import;
}

void Parser::parse_named_imports(ImportDeclaration& import) {
    while (check(TokenType::IDENTIFIER) || check(TokenType::ASTERISK)) {
        ImportSpecifier spec;

        if (match(TokenType::ASTERISK)) {
            spec.imported_name = "*";
            if (match(TokenType::AS)) {
                if (check(TokenType::IDENTIFIER)) {
                    spec.local_name = current_token().value;
                    advance();
                } else {
                    spec.local_name = "*";
                }
            } else {
                spec.local_name = "*";
            }
        } else if (check(TokenType::IDENTIFIER)) {
            spec.imported_name = current_token().value;
            spec.local_name = current_token().value;
            advance();

            if (match(TokenType::AS)) {
                if (check(TokenType::IDENTIFIER)) {
                    spec.local_name = current_token().value;
                    advance();
                }
            }
        }

        import.specifiers.push_back(spec);

        if (!match(TokenType::COMMA)) {
            break;
        }
    }
}

ExportDeclaration Parser::parse_export() {
    ExportDeclaration exp;
    exp.has_default = false;
    exp.has_source = false;

    advance();

    if (match(TokenType::DEFAULT)) {
        exp.has_default = true;
        if (check(TokenType::IDENTIFIER) || check(TokenType::FUNCTION) ||
            check(TokenType::CLASS)) {
            exp.default_export = current_token().value;
            advance();
        }
        return exp;
    }

    if (check(TokenType::IDENTIFIER)) {
        if (current_token().value == "function" || current_token().value == "class") {
            advance();
        }
        if (check(TokenType::IDENTIFIER)) {
            exp.default_export = current_token().value;
            advance();
        }
        return exp;
    }

    if (match(TokenType::LBRACE)) {
        parse_export_named(exp);
        match(TokenType::RBRACE);

        if (match(TokenType::FROM)) {
            exp.has_source = true;
            if (check(TokenType::STRING)) {
                exp.source = extract_string_value(current_token().value);
                advance();
            }
        }
    }

    return exp;
}

void Parser::parse_export_named(ExportDeclaration& exp) {
    while (check(TokenType::IDENTIFIER) || check(TokenType::ASTERISK)) {
        ExportSpecifier spec;

        if (match(TokenType::ASTERISK)) {
            spec.exported_name = "*";
            if (match(TokenType::AS)) {
                if (check(TokenType::IDENTIFIER)) {
                    spec.exported_name = current_token().value;
                    advance();
                }
            } else {
                spec.exported_name = "*";
            }
        } else if (check(TokenType::IDENTIFIER)) {
            spec.local_name = current_token().value;
            spec.exported_name = current_token().value;
            advance();

            if (match(TokenType::AS)) {
                if (check(TokenType::IDENTIFIER)) {
                    spec.exported_name = current_token().value;
                    advance();
                }
            }
        }

        exp.specifiers.push_back(spec);

        if (!match(TokenType::COMMA)) {
            break;
        }
    }
}

ASTNode Parser::parse() {
    ASTNode ast;

    while (current_token().type != TokenType::END_OF_FILE) {
        if (match(TokenType::IMPORT)) {
            pos_--;
            ImportDeclaration import = parse_import();
            if (!import.source.empty()) {
                ast.imports.push_back(import);
            }
        } else if (match(TokenType::EXPORT)) {
            pos_--;
            ExportDeclaration exp = parse_export();
            ast.exports.push_back(exp);
        } else {
            advance();
        }
    }

    return ast;
}

}
