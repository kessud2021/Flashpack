#pragma once

#include <string>

namespace flashpack {
namespace js {

enum class TokenType {
    Identifier,
    Keyword,
    Number,
    String,
    TemplateLiteral,
    TemplateStart,
    TemplateMiddle,
    TemplateEnd,
    RegexLiteral,
    Punctuator,
    LineComment,
    BlockComment,
    Whitespace,
    Newline,
    EOF_TOKEN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
    int column;

    Token(TokenType t = TokenType::EOF_TOKEN, const std::string& v = "", int l = 0, int c = 0)
        : type(t), value(v), line(l), column(c) {}
};

bool is_keyword(const std::string& word);
bool can_start_regex(TokenType prev_type);

}
}
