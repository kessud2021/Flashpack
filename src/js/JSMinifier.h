#pragma once

#include <string>
#include <vector>
#include "Token.h"

namespace flashpack {
namespace js {

class JSMinifier {
public:
    JSMinifier();

    std::string minify(const std::string& source, bool keep_sourcemap = true);

private:
    bool needs_space_between(const Token& prev, const Token& next);
    bool should_keep_newline(const Token& prev, const Token& next);
};

}
}
