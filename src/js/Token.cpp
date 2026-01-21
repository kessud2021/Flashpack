#include "Token.h"
#include <unordered_set>

namespace flashpack {
namespace js {

static const std::unordered_set<std::string> KEYWORDS = {
    "abstract", "arguments", "await", "boolean", "break", "byte", "case", "catch", "char",
    "class", "const", "continue", "debugger", "default", "delete", "do", "double", "else",
    "enum", "eval", "export", "extends", "false", "final", "finally", "float", "for",
    "function", "goto", "if", "implements", "import", "in", "instanceof", "int", "interface",
    "let", "long", "native", "new", "null", "package", "private", "protected", "public",
    "return", "short", "static", "super", "switch", "synchronized", "this", "throw", "throws",
    "transient", "true", "try", "typeof", "var", "void", "volatile", "while", "with", "yield"
};

bool is_keyword(const std::string& word) {
    return KEYWORDS.count(word) > 0;
}

bool can_start_regex(TokenType prev_type) {
    switch (prev_type) {
        case TokenType::EOF_TOKEN:
        case TokenType::Punctuator:
        case TokenType::Keyword:
        case TokenType::LineComment:
        case TokenType::BlockComment:
        case TokenType::Newline:
            return true;
        default:
            return false;
    }
}

}
}
