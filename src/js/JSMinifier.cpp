#include "JSMinifier.h"
#include "Tokenizer.h"
#include <sstream>
#include <cctype>

namespace flashpack {
namespace js {

JSMinifier::JSMinifier() {}

bool JSMinifier::needs_space_between(const Token& prev, const Token& next) {
    if (prev.type == TokenType::EOF_TOKEN || next.type == TokenType::EOF_TOKEN) {
        return false;
    }

    if (prev.type == TokenType::Newline || next.type == TokenType::Newline) {
        return false;
    }

    if (prev.type == TokenType::LineComment || prev.type == TokenType::BlockComment) {
        return false;
    }

    if (next.type == TokenType::LineComment || next.type == TokenType::BlockComment) {
        return false;
    }

    if (prev.type == TokenType::Punctuator) {
        if (prev.value == "(" || prev.value == "[" || prev.value == "{" ||
            prev.value == "." || prev.value == "," || prev.value == ";") {
            return false;
        }
        if (prev.value == "!" || prev.value == "~" || prev.value == "+" ||
            prev.value == "-" || prev.value == "++" || prev.value == "--") {
            if (next.type == TokenType::Number || next.type == TokenType::String) {
                return true;
            }
            if (next.type == TokenType::Identifier || next.type == TokenType::Keyword) {
                return true;
            }
            if (next.type == TokenType::Punctuator) {
                if (next.value == "(" || next.value == "[" || next.value == "{") {
                    return true;
                }
            }
        }
    }

    if (next.type == TokenType::Punctuator) {
        if (next.value == ")" || next.value == "]" || next.value == "}" ||
            next.value == "." || next.value == "," || next.value == ";" ||
            next.value == ":" || next.value == "++") {
            return false;
        }
    }

    if (prev.type == TokenType::Identifier || prev.type == TokenType::Keyword) {
        if (next.type == TokenType::Identifier || next.type == TokenType::Keyword) {
            return true;
        }
        if (next.type == TokenType::Number) {
            if (prev.value == "0" || (prev.value.length() > 0 && std::isdigit(prev.value[0]))) {
                return false;
            }
            return true;
        }
    }

    if (prev.type == TokenType::Number) {
        if (next.type == TokenType::Number) {
            if (prev.value.find('.') != std::string::npos &&
                next.value[0] == '.') {
                return true;
            }
            return false;
        }
        if (next.type == TokenType::Identifier || next.type == TokenType::Keyword) {
            if (next.value == "in" || next.value == "instanceof") {
                return true;
            }
            return false;
        }
    }

    if (prev.type == TokenType::String || prev.type == TokenType::RegexLiteral ||
        prev.type == TokenType::TemplateLiteral) {
        if (next.type == TokenType::Identifier || next.type == TokenType::Keyword) {
            return true;
        }
        if (next.type == TokenType::Number) {
            return true;
        }
    }

    if (prev.type == TokenType::Punctuator) {
        if (prev.value == "+" || prev.value == "-" || prev.value == "++" || prev.value == "--") {
            if (next.type == TokenType::Punctuator &&
                (next.value == "+" || next.value == "-" || next.value == "++" || next.value == "--")) {
                return true;
            }
        }
    }

    if ((prev.type == TokenType::Keyword && prev.value == "return") ||
        (prev.type == TokenType::Keyword && prev.value == "throw") ||
        (prev.type == TokenType::Keyword && prev.value == "case") ||
        (prev.type == TokenType::Keyword && prev.value == "typeof") ||
        (prev.type == TokenType::Keyword && prev.value == "delete") ||
        (prev.type == TokenType::Keyword && prev.value == "void") ||
        (prev.type == TokenType::Keyword && prev.value == "new")) {
        if (next.type == TokenType::Identifier || next.type == TokenType::Keyword ||
            next.type == TokenType::Number || next.type == TokenType::String ||
            next.type == TokenType::TemplateLiteral ||
            next.type == TokenType::RegexLiteral ||
            (next.type == TokenType::Punctuator && 
             (next.value == "(" || next.value == "-" || next.value == "--" || 
              next.value == "+" || next.value == "++" || next.value == "!" || 
              next.value == "~" || next.value == "["))) {
            return true;
        }
    }

    return false;
}

bool JSMinifier::should_keep_newline(const Token& prev, const Token& next) {
    if (prev.type == TokenType::EOF_TOKEN || next.type == TokenType::EOF_TOKEN) {
        return false;
    }

    if (prev.type == TokenType::LineComment) {
        return true;
    }

    if (prev.type == TokenType::Keyword && (prev.value == "return" || prev.value == "throw")) {
        if (next.type == TokenType::Punctuator && (next.value == ";" || next.value == "}")) {
            return true;
        }
    }

    return false;
}

std::string JSMinifier::minify(const std::string& source, bool keep_sourcemap) {
    Tokenizer tokenizer(source);
    std::vector<Token> tokens = tokenizer.tokenize();

    std::ostringstream output;
    Token prev(TokenType::EOF_TOKEN);

    for (size_t i = 0; i < tokens.size(); ++i) {
        const Token& token = tokens[i];

        if (token.type == TokenType::LineComment || token.type == TokenType::BlockComment) {
            continue;
        }

        if (token.type == TokenType::Whitespace) {
            continue;
        }

        if (token.type == TokenType::Newline) {
            Token next = (i + 1 < tokens.size()) ? tokens[i + 1] : Token(TokenType::EOF_TOKEN);
            if (should_keep_newline(prev, next)) {
                output << "\n";
            }
            continue;
        }

        if (token.type == TokenType::EOF_TOKEN) {
            break;
        }

        if (prev.type != TokenType::EOF_TOKEN && needs_space_between(prev, token)) {
            output << " ";
        }

        output << token.value;
        prev = token;
    }

    std::string result = output.str();

    if (keep_sourcemap && source.find("//# sourceMappingURL=") != std::string::npos) {
        size_t sourcemap_pos = source.rfind("//# sourceMappingURL=");
        if (sourcemap_pos != std::string::npos) {
            size_t end = source.find('\n', sourcemap_pos);
            if (end == std::string::npos) {
                end = source.length();
            }
            std::string sourcemap_ref = source.substr(sourcemap_pos, end - sourcemap_pos);
            result += "\n" + sourcemap_ref;
        }
    }

    return result;
}

}
}
