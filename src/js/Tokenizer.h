#pragma once

#include "Token.h"
#include <vector>
#include <string>

namespace flashpack {
namespace js {

class Tokenizer {
public:
    explicit Tokenizer(const std::string& source);

    std::vector<Token> tokenize();

private:
    std::string source_;
    size_t pos_;
    int line_;
    int column_;

    char current();
    char peek(size_t offset = 1);
    void advance();
    void skip_whitespace_no_newline();

    Token read_string(char quote);
    Token read_template_literal();
    Token read_number();
    Token read_identifier();
    Token read_regex_literal();
    Token read_punctuator();
    Token read_line_comment();
    Token read_block_comment();

    bool is_identifier_start(char c);
    bool is_identifier_continue(char c);
    bool is_digit(char c);
};

}
}
