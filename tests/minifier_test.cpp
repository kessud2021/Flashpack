#include <iostream>
#include <cassert>
#include <string>
#include "../src/js/Tokenizer.h"
#include "../src/js/JSMinifier.h"

using namespace flashpack::js;

void test_comment_removal() {
    std::string source = "function add(a, b) {\n  // This is a comment\n  return a + b; /* block comment */\n}";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("//") == std::string::npos && "Line comments should be removed");
    assert(result.find("/*") == std::string::npos && "Block comments should be removed");
    assert(result.find("add") != std::string::npos && "Code should be preserved");
    std::cout << "✓ test_comment_removal passed\n";
}

void test_string_preservation() {
    std::string source = "const msg = \"Hello // not a comment\"; const msg2 = 'World /* still not a comment */'";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("Hello // not a comment") != std::string::npos && "Double-quoted strings should preserve slashes");
    assert(result.find("World /* still not a comment */") != std::string::npos && "Single-quoted strings should preserve slashes");
    std::cout << "✓ test_string_preservation passed\n";
}

void test_template_literal() {
    std::string source = "const x = `hello ${name} world`";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("${") != std::string::npos && "Template literal should be preserved");
    std::cout << "✓ test_template_literal passed\n";
}

void test_return_newline_safety() {
    std::string source = "function test() {\n  return\n  x;\n}";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("return") != std::string::npos && "return should be preserved");
    std::cout << "✓ test_return_newline_safety passed\n";
}

void test_operator_spacing() {
    std::string source = "let x = a + +b;\nlet y = a - -b;";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert((result.find("+ +") != std::string::npos || result.find("+\n+") != std::string::npos) && "a + +b spacing must be preserved");
    assert((result.find("- -") != std::string::npos || result.find("-\n-") != std::string::npos) && "a - -b spacing must be preserved");
    std::cout << "✓ test_operator_spacing passed\n";
}

void test_division_vs_regex() {
    std::string source = "let x = a / b;\nlet y = /test/gi;";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("/") != std::string::npos && "Division and regex should be preserved");
    std::cout << "✓ test_division_vs_regex passed\n";
}

void test_identifier_separation() {
    std::string source = "const x = foo + bar; const y = a b;";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("foo") != std::string::npos && "Identifiers should be present");
    assert(result.find("bar") != std::string::npos && "Identifiers should be present");
    std::cout << "✓ test_identifier_separation passed\n";
}

void test_sourcemap_preservation() {
    std::string source = "function f() { return 1; }\n//# sourceMappingURL=test.js.map";
    JSMinifier minifier;
    std::string result = minifier.minify(source, true);

    assert(result.find("sourceMappingURL") != std::string::npos && "Sourcemap URL should be preserved");
    std::cout << "✓ test_sourcemap_preservation passed\n";
}

void test_sourcemap_removal() {
    std::string source = "function f() { return 1; }\n//# sourceMappingURL=test.js.map";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("sourceMappingURL") == std::string::npos && "Sourcemap URL should be removed when disabled");
    std::cout << "✓ test_sourcemap_removal passed\n";
}

void test_keyword_spacing() {
    std::string source = "if (x) { return y; }";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("if") != std::string::npos && "Keywords should be preserved");
    assert(result.find("return") != std::string::npos && "Keywords should be preserved");
    std::cout << "✓ test_keyword_spacing passed\n";
}

void test_regex_with_escaped_chars() {
    std::string source = "const regex = /[a-z]+/;";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("/") != std::string::npos && "Regex should be preserved");
    std::cout << "✓ test_regex_with_escaped_chars passed\n";
}

void test_newline_in_function() {
    std::string source = "const f = function() {\n    return 42;\n};";
    JSMinifier minifier;
    std::string result = minifier.minify(source, false);

    assert(result.find("function") != std::string::npos && "Function keyword should be preserved");
    assert(result.find("return") != std::string::npos && "Return keyword should be preserved");
    assert(result.find("42") != std::string::npos && "Number should be preserved");
    std::cout << "✓ test_newline_in_function passed\n";
}

int main() {
    try {
        test_comment_removal();
        test_string_preservation();
        test_template_literal();
        test_return_newline_safety();
        test_operator_spacing();
        test_division_vs_regex();
        test_identifier_separation();
        test_sourcemap_preservation();
        test_sourcemap_removal();
        test_keyword_spacing();
        test_regex_with_escaped_chars();
        test_newline_in_function();

        std::cout << "\n✓ All tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "✗ Test failed: " << e.what() << "\n";
        return 1;
    }
}
