#pragma once

#include <string>
#include <vector>
#include <string_view>

namespace flashpack {

enum class TokenType {
    IMPORT,
    EXPORT,
    FROM,
    DEFAULT,
    CONST,
    LET,
    VAR,
    FUNCTION,
    CLASS,
    ASYNC,
    AWAIT,
    IDENTIFIER,
    STRING,
    NUMBER,
    TEMPLATE,
    LBRACE,
    RBRACE,
    LPAREN,
    RPAREN,
    COMMA,
    SEMICOLON,
    COLON,
    AS,
    ASTERISK,
    DOT,
    ARROW,
    EQUALS,
    COMMENT,
    WHITESPACE,
    UNKNOWN,
    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;
};

class Scanner {
public:
    explicit Scanner(const std::string& source);

    std::vector<Token> scan();
    std::vector<Token> scan_for_imports_exports();

private:
    std::string source_;
    size_t pos_;
    int line_;
    int column_;

    char current_char();
    char peek_char(size_t offset = 1);
    void advance();
    void skip_whitespace();
    void skip_line_comment();
    void skip_block_comment();

    Token scan_string(char quote);
    Token scan_template_literal();
    Token scan_number();
    Token scan_identifier();
    Token scan_regex_or_divide();

    Token next_token();
    TokenType match_keyword(const std::string& word);
};

}
