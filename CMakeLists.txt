cmake_minimum_required(VERSION 3.16)
project(flashpack CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")

set(SOURCES
    src/main.cpp
    src/cli/args.cpp
    src/cli/cli.cpp
    src/logger/logger.cpp
    src/error/error.cpp
    src/scanner/scanner.cpp
    src/parser/parser.cpp
    src/parser/ast.cpp
    src/resolver/resolver.cpp
    src/module_graph/module.cpp
    src/module_graph/module_graph.cpp
    src/bundler/bundler.cpp
    src/bundler/minifier.cpp
    src/bundler/sourcemap.cpp
    src/js/Token.cpp
    src/js/Tokenizer.cpp
    src/js/JSMinifier.cpp
)

set(HEADERS
    src/cli/args.h
    src/cli/cli.h
    src/logger/logger.h
    src/error/error.h
    src/scanner/scanner.h
    src/parser/parser.h
    src/parser/ast.h
    src/resolver/resolver.h
    src/module_graph/module.h
    src/module_graph/module_graph.h
    src/bundler/bundler.h
    src/bundler/minifier.h
    src/bundler/sourcemap.h
)

add_executable(flashpack ${SOURCES} ${HEADERS})

target_include_directories(flashpack PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

add_executable(flashpack_tests tests/minifier_test.cpp
    src/js/Token.cpp
    src/js/Tokenizer.cpp
    src/js/JSMinifier.cpp
)

target_include_directories(flashpack_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
