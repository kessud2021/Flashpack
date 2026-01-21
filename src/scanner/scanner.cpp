#include "scanner.h"
#include <cctype>
#include <algorithm>

namespace flashpack {

Scanner::Scanner(const std::string& source)
    : source_(source), pos_(0), line_(1), column_(1) {}

char Scanner::current_char() {
    if (pos_ >= source_.length()) return '\0';
    return source_[pos_];
}

char Scanner::peek_char(size_t offset) {
    if (pos_ + offset >= source_.length()) return '\0';
    return source_[pos_ + offset];
}

void Scanner::advance() {
    if (pos_ < source_.length()) {
        if (source_[pos_] == '\n') {
            line_++;
            column_ = 1;
        } else {
            column_++;
        }
        pos_++;
    }
}

void Scanner::skip_whitespace() {
    while (std::isspace(current_char())) {
        advance();
    }
}

void Scanner::skip_line_comment() {
    if (current_char() == '/' && peek_char() == '/') {
        advance();
        advance();
        while (current_char() != '\n' && current_char() != '\0') {
            advance();
        }
    }
}

void Scanner::skip_block_comment() {
    if (current_char() == '/' && peek_char() == '*') {
        advance();
        advance();
        while (!(current_char() == '*' && peek_char() == '/') && current_char() != '\0') {
            advance();
        }
        if (current_char() == '*' && peek_char() == '/') {
            advance();
            advance();
        }
    }
}

Token Scanner::scan_string(char quote) {
    int start_line = line_;
    int start_column = column_;
    std::string value;
    value += quote;
    advance();

    while (current_char() != quote && current_char() != '\0') {
        if (current_char() == '\\') {
            value += current_char();
            advance();
            if (current_char() != '\0') {
                value += current_char();
                advance();
            }
        } else {
            value += current_char();
            advance();
        }
    }

    if (current_char() == quote) {
        value += quote;
        advance();
    }

    return Token{TokenType::STRING, value, start_line, start_column};
}

Token Scanner::scan_template_literal() {
    int start_line = line_;
    int start_column = column_;
    std::string value;
    value += '`';
    advance();

    while (current_char() != '`' && current_char() != '\0') {
        if (current_char() == '\\') {
            value += current_char();
            advance();
            if (current_char() != '\0') {
                value += current_char();
                advance();
            }
        } else if (current_char() == '$' && peek_char() == '{') {
            value += current_char();
            advance();
            value += current_char();
            advance();
            int brace_depth = 1;
            while (brace_depth > 0 && current_char() != '\0') {
                if (current_char() == '{') brace_depth++;
                if (current_char() == '}') brace_depth--;
                value += current_char();
                advance();
            }
        } else {
            value += current_char();
            advance();
        }
    }

    if (current_char() == '`') {
        value += '`';
        advance();
    }

    return Token{TokenType::TEMPLATE, value, start_line, start_column};
}

Token Scanner::scan_number() {
    int start_line = line_;
    int start_column = column_;
    std::string value;

    while (std::isdigit(current_char()) || current_char() == '.') {
        value += current_char();
        advance();
    }

    return Token{TokenType::NUMBER, value, start_line, start_column};
}

Token Scanner::scan_identifier() {
    int start_line = line_;
    int start_column = column_;
    std::string value;

    while (std::isalnum(current_char()) || current_char() == '_' || current_char() == '$') {
        value += current_char();
        advance();
    }

    TokenType type = match_keyword(value);
    return Token{type, value, start_line, start_column};
}

Token Scanner::scan_regex_or_divide() {
    int start_line = line_;
    int start_column = column_;
    advance();

    if (current_char() == '/') {
        advance();
        return Token{TokenType::UNKNOWN, "//", start_line, start_column};
    }

    if (current_char() == '*') {
        advance();
        return Token{TokenType::UNKNOWN, "/*", start_line, start_column};
    }

    return Token{TokenType::UNKNOWN, "/", start_line, start_column};
}

TokenType Scanner::match_keyword(const std::string& word) {
    if (word == "import") return TokenType::IMPORT;
    if (word == "export") return TokenType::EXPORT;
    if (word == "from") return TokenType::FROM;
    if (word == "default") return TokenType::DEFAULT;
    if (word == "const") return TokenType::CONST;
    if (word == "let") return TokenType::LET;
    if (word == "var") return TokenType::VAR;
    if (word == "function") return TokenType::FUNCTION;
    if (word == "class") return TokenType::CLASS;
    if (word == "async") return TokenType::ASYNC;
    if (word == "await") return TokenType::AWAIT;
    if (word == "as") return TokenType::AS;
    return TokenType::IDENTIFIER;
}

Token Scanner::next_token() {
    skip_whitespace();

    int start_line = line_;
    int start_column = column_;
    char ch = current_char();

    if (ch == '\0') {
        return Token{TokenType::END_OF_FILE, "", start_line, start_column};
    }

    if (ch == '\'' || ch == '"') {
        return scan_string(ch);
    }

    if (ch == '`') {
        return scan_template_literal();
    }

    if (std::isdigit(ch)) {
        return scan_number();
    }

    if (std::isalpha(ch) || ch == '_' || ch == '$') {
        return scan_identifier();
    }

    if (ch == '{') {
        advance();
        return Token{TokenType::LBRACE, "{", start_line, start_column};
    }
    if (ch == '}') {
        advance();
        return Token{TokenType::RBRACE, "}", start_line, start_column};
    }
    if (ch == '(') {
        advance();
        return Token{TokenType::LPAREN, "(", start_line, start_column};
    }
    if (ch == ')') {
        advance();
        return Token{TokenType::RPAREN, ")", start_line, start_column};
    }
    if (ch == ',') {
        advance();
        return Token{TokenType::COMMA, ",", start_line, start_column};
    }
    if (ch == ';') {
        advance();
        return Token{TokenType::SEMICOLON, ";", start_line, start_column};
    }
    if (ch == ':') {
        advance();
        return Token{TokenType::COLON, ":", start_line, start_column};
    }
    if (ch == '*') {
        advance();
        return Token{TokenType::ASTERISK, "*", start_line, start_column};
    }
    if (ch == '.') {
        advance();
        if (current_char() == '.' && peek_char() == '.') {
            advance();
            advance();
            return Token{TokenType::UNKNOWN, "...", start_line, start_column};
        }
        return Token{TokenType::DOT, ".", start_line, start_column};
    }
    if (ch == '=' && peek_char() == '>') {
        advance();
        advance();
        return Token{TokenType::ARROW, "=>", start_line, start_column};
    }
    if (ch == '=') {
        advance();
        return Token{TokenType::EQUALS, "=", start_line, start_column};
    }

    advance();
    return Token{TokenType::UNKNOWN, std::string(1, ch), start_line, start_column};
}

std::vector<Token> Scanner::scan() {
    std::vector<Token> tokens;

    while (true) {
        Token token = next_token();
        if (token.type == TokenType::END_OF_FILE) {
            break;
        }
        tokens.push_back(token);
    }

    return tokens;
}

std::vector<Token> Scanner::scan_for_imports_exports() {
    std::vector<Token> tokens;

    while (true) {
        skip_whitespace();

        if (current_char() == '/' && peek_char() == '/') {
            skip_line_comment();
            continue;
        }

        if (current_char() == '/' && peek_char() == '*') {
            skip_block_comment();
            continue;
        }

        Token token = next_token();

        if (token.type == TokenType::IMPORT || token.type == TokenType::EXPORT ||
            token.type == TokenType::STRING || token.type == TokenType::FROM ||
            token.type == TokenType::IDENTIFIER || token.type == TokenType::DEFAULT ||
            token.type == TokenType::LBRACE || token.type == TokenType::RBRACE ||
            token.type == TokenType::ASTERISK || token.type == TokenType::AS ||
            token.type == TokenType::COMMA || token.type == TokenType::SEMICOLON ||
            token.type == TokenType::EQUALS) {
            tokens.push_back(token);
        }

        if (token.type == TokenType::END_OF_FILE) {
            break;
        }
    }

    return tokens;
}

}
