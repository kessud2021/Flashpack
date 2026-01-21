#pragma once

#include "args.h"
#include "../logger/logger.h"

namespace flashpack {

class CLI {
public:
    CLI();

    int run(int argc, char* argv[]);

private:
    Logger logger_;

    int handle_bundle(const Arguments& args);
    int handle_graph(const Arguments& args);
    int handle_version();
    int handle_help();
};

}
