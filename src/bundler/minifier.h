#pragma once

#include <string>

namespace flashpack {

class Minifier {
public:
    Minifier();

    std::string minify(const std::string& source, bool keep_sourcemap = true);

private:
};

}
