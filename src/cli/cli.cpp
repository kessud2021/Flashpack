#include "cli.h"
#include "../bundler/bundler.h"
#include "../error/error.h"
#include <iostream>

namespace flashpack {

CLI::CLI() : logger_(Logger::Level::INFO) {}

int CLI::handle_version() {
    std::cout << "Flashpack version 1.0.0\n";
    return 0;
}

int CLI::handle_help() {
    std::cout << "Flashpack - JavaScript Module Bundler\n\n";
    std::cout << "Usage: flashpack <command> [options]\n\n";
    std::cout << "Commands:\n";
    std::cout << "  bundle      Bundle JavaScript modules\n";
    std::cout << "  graph       Display dependency graph\n";
    std::cout << "  version     Show version\n\n";
    std::cout << "Bundle Options:\n";
    std::cout << "  --entry <path>       Entry point (required)\n";
    std::cout << "  --out <path>         Output file (required)\n";
    std::cout << "  --no-minify          Disable minification\n";
    std::cout << "  --no-sourcemap       Disable sourcemap generation\n";
    std::cout << "  --verbose            Enable verbose logging\n\n";
    std::cout << "Graph Options:\n";
    std::cout << "  --entry <path>       Entry point (required)\n";
    std::cout << "  --verbose            Enable verbose logging\n";
    return 0;
}

int CLI::handle_bundle(const Arguments& args) {
    if (!args.has("entry")) {
        logger_.error("--entry is required for bundle command");
        return 1;
    }

    if (!args.has("out")) {
        logger_.error("--out is required for bundle command");
        return 1;
    }

    std::string entry = args.get("entry").value();
    std::string output = args.get("out").value();
    bool minify = !args.has("no-minify");
    bool sourcemap = !args.has("no-sourcemap");
    bool verbose = args.has("verbose");

    if (verbose) {
        logger_.set_level(Logger::Level::DEBUG);
    }

    try {
        Bundler bundler;
        bundler.bundle(entry, output, minify, sourcemap, verbose);
        return 0;
    } catch (const Error& e) {
        logger_.error(e.what());
        return 1;
    }
}

int CLI::handle_graph(const Arguments& args) {
    if (!args.has("entry")) {
        logger_.error("--entry is required for graph command");
        return 1;
    }

    std::string entry = args.get("entry").value();
    bool verbose = args.has("verbose");

    if (verbose) {
        logger_.set_level(Logger::Level::DEBUG);
    }

    try {
        Bundler bundler;
        bundler.generate_graph(entry, verbose);
        return 0;
    } catch (const Error& e) {
        logger_.error(e.what());
        return 1;
    }
}

int CLI::run(int argc, char* argv[]) {
    Arguments args;
    args.parse(argc, argv);

    if (args.command().empty() || args.command() == "help") {
        return handle_help();
    }

    if (args.command() == "version") {
        return handle_version();
    }

    if (args.command() == "bundle") {
        return handle_bundle(args);
    }

    if (args.command() == "graph") {
        return handle_graph(args);
    }

    logger_.error("Unknown command: " + args.command());
    return 1;
}

}
