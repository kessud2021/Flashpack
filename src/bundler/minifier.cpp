#include "minifier.h"
#include "../js/JSMinifier.h"

namespace flashpack {

Minifier::Minifier() {}

std::string Minifier::minify(const std::string& source, bool keep_sourcemap) {
    js::JSMinifier js_minifier;
    return js_minifier.minify(source, keep_sourcemap);
}

}
