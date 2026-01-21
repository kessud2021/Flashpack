#include "Tokenizer.h"
#include <cctype>

namespace flashpack {
namespace js {

Tokenizer::Tokenizer(const std::string& source)
    : source_(source), pos_(0), line_(1), column_(1) {}

char Tokenizer::current() {
    if (pos_ >= source_.length()) return '\0';
    return source_[pos_];
}

char Tokenizer::peek(size_t offset) {
    if (pos_ + offset >= source_.length()) return '\0';
    return source_[pos_ + offset];
}

void Tokenizer::advance() {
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

void Tokenizer::skip_whitespace_no_newline() {
    while (current() == ' ' || current() == '\t' || current() == '\r') {
        advance();
    }
}

bool Tokenizer::is_identifier_start(char c) {
    return std::isalpha(c) || c == '_' || c == '$';
}

bool Tokenizer::is_identifier_continue(char c) {
    return std::isalnum(c) || c == '_' || c == '$';
}

bool Tokenizer::is_digit(char c) {
    return std::isdigit(c);
}

Token Tokenizer::read_string(char quote) {
    int start_line = line_;
    int start_col = column_;
    std::string value;
    value += quote;
    advance();

    while (current() != quote && current() != '\0') {
        if (current() == '\\') {
            value += current();
            advance();
            if (current() != '\0') {
                value += current();
                advance();
            }
        } else {
            value += current();
            advance();
        }
    }

    if (current() == quote) {
        value += quote;
        advance();
    }

    return Token(TokenType::String, value, start_line, start_col);
}

Token Tokenizer::read_template_literal() {
    int start_line = line_;
    int start_col = column_;
    std::string value;
    value += '`';
    advance();

    while (current() != '`' && current() != '\0') {
        if (current() == '\\') {
            value += current();
            advance();
            if (current() != '\0') {
                value += current();
                advance();
            }
        } else if (current() == '$' && peek() == '{') {
            value += current();
            advance();
            value += current();
            advance();

            int brace_depth = 1;
            while (brace_depth > 0 && current() != '\0') {
                if (current() == '{') brace_depth++;
                else if (current() == '}') brace_depth--;

                if (current() == '"' || current() == '\'' || current() == '`') {
                    char quote_char = current();
                    value += current();
                    advance();
                    while (current() != quote_char && current() != '\0') {
                        if (current() == '\\') {
                            value += current();
                            advance();
                        }
                        if (current() != '\0') {
                            value += current();
                            advance();
                        }
                    }
                    if (current() == quote_char) {
                        value += current();
                        advance();
                    }
                } else {
                    value += current();
                    advance();
                }
            }
        } else {
            value += current();
            advance();
        }
    }

    if (current() == '`') {
        value += '`';
        advance();
    }

    return Token(TokenType::TemplateLiteral, value, start_line, start_col);
}

Token Tokenizer::read_number() {
    int start_line = line_;
    int start_col = column_;
    std::string value;

    while (is_digit(current()) || current() == '.') {
        value += current();
        advance();
    }

    if ((current() == 'e' || current() == 'E') &&
        (peek() == '+' || peek() == '-' || is_digit(peek()))) {
        value += current();
        advance();
        if (current() == '+' || current() == '-') {
            value += current();
            advance();
        }
        while (is_digit(current())) {
            value += current();
            advance();
        }
    }

    return Token(TokenType::Number, value, start_line, start_col);
}

Token Tokenizer::read_identifier() {
    int start_line = line_;
    int start_col = column_;
    std::string value;

    while (is_identifier_continue(current())) {
        value += current();
        advance();
    }

    TokenType type = is_keyword(value) ? TokenType::Keyword : TokenType::Identifier;
    return Token(type, value, start_line, start_col);
}

Token Tokenizer::read_regex_literal() {
    int start_line = line_;
    int start_col = column_;
    std::string value;
    value += '/';
    advance();

    while (current() != '/' && current() != '\0') {
        if (current() == '\\') {
            value += current();
            advance();
            if (current() != '\0') {
                value += current();
                advance();
            }
        } else if (current() == '[') {
            value += current();
            advance();
            while (current() != ']' && current() != '\0') {
                if (current() == '\\') {
                    value += current();
                    advance();
                }
                if (current() != '\0') {
                    value += current();
                    advance();
                }
            }
            if (current() == ']') {
                value += current();
                advance();
            }
        } else {
            value += current();
            advance();
        }
    }

    if (current() == '/') {
        value += '/';
        advance();

        while (std::isalpha(current())) {
            value += current();
            advance();
        }
    }

    return Token(TokenType::RegexLiteral, value, start_line, start_col);
}

Token Tokenizer::read_line_comment() {
    int start_line = line_;
    int start_col = column_;
    std::string value;
    value += '/';
    value += '/';
    advance();
    advance();

    while (current() != '\n' && current() != '\0') {
        value += current();
        advance();
    }

    return Token(TokenType::LineComment, value, start_line, start_col);
}

Token Tokenizer::read_block_comment() {
    int start_line = line_;
    int start_col = column_;
    std::string value;
    value += '/';
    value += '*';
    advance();
    advance();

    while (!(current() == '*' && peek() == '/') && current() != '\0') {
        value += current();
        advance();
    }

    if (current() == '*' && peek() == '/') {
        value += '*';
        value += '/';
        advance();
        advance();
    }

    return Token(TokenType::BlockComment, value, start_line, start_col);
}

Token Tokenizer::read_punctuator() {
    int start_line = line_;
    int start_col = column_;
    char ch = current();
    advance();

    std::string value(1, ch);

    if ((ch == '=' || ch == '!' || ch == '<' || ch == '>' || ch == '&' || ch == '|' || ch == '+' || ch == '-' || ch == '*' || ch == '%' || ch == '^') &&
        current() == '=') {
        value += current();
        advance();
        if ((ch == '=' || ch == '!' || ch == '<' || ch == '>') && current() == '=') {
            value += current();
            advance();
        }
    } else if ((ch == '&' || ch == '|') && current() == ch) {
        value += current();
        advance();
    } else if (ch == '.' && current() == '.' && peek() == '.') {
        value += current();
        advance();
        value += current();
        advance();
    } else if (ch == '<' && current() == '<') {
        value += current();
        advance();
        if (current() == '=') {
            value += current();
            advance();
        }
    } else if (ch == '>' && current() == '>') {
        value += current();
        advance();
        if (current() == '>') {
            value += current();
            advance();
            if (current() == '=') {
                value += current();
                advance();
            }
        } else if (current() == '=') {
            value += current();
            advance();
        }
    } else if (ch == '+' && current() == '+') {
        value += current();
        advance();
    } else if (ch == '-' && current() == '-') {
        value += current();
        advance();
    } else if (ch == '*' && current() == '*') {
        value += current();
        advance();
        if (current() == '=') {
            value += current();
            advance();
        }
    }

    return Token(TokenType::Punctuator, value, start_line, start_col);
}

std::vector<Token> Tokenizer::tokenize() {
    std::vector<Token> tokens;
    TokenType last_type = TokenType::EOF_TOKEN;

    while (current() != '\0') {
        skip_whitespace_no_newline();

        if (current() == '\n') {
            int start_line = line_;
            int start_col = column_;
            advance();
            tokens.push_back(Token(TokenType::Newline, "\n", start_line, start_col));
            last_type = TokenType::Newline;
            continue;
        }

        if (current() == '\0') break;

        if (current() == '"' || current() == '\'') {
            Token tok = read_string(current());
            tokens.push_back(tok);
            last_type = tok.type;
        } else if (current() == '`') {
            Token tok = read_template_literal();
            tokens.push_back(tok);
            last_type = tok.type;
        } else if (current() == '/' && peek() == '/') {
            Token tok = read_line_comment();
            tokens.push_back(tok);
            last_type = tok.type;
        } else if (current() == '/' && peek() == '*') {
            Token tok = read_block_comment();
            tokens.push_back(tok);
            last_type = tok.type;
        } else if (current() == '/' && can_start_regex(last_type)) {
            Token tok = read_regex_literal();
            tokens.push_back(tok);
            last_type = tok.type;
        } else if (is_digit(current())) {
            Token tok = read_number();
            tokens.push_back(tok);
            last_type = tok.type;
        } else if (is_identifier_start(current())) {
            Token tok = read_identifier();
            tokens.push_back(tok);
            last_type = tok.type;
        } else {
            Token tok = read_punctuator();
            tokens.push_back(tok);
            last_type = tok.type;
        }
    }

    tokens.push_back(Token(TokenType::EOF_TOKEN, "", line_, column_));
    return tokens;
}

}
}
