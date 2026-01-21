#include "cli/cli.h"

int main(int argc, char* argv[]) {
    flashpack::CLI cli;
    return cli.run(argc, argv);
}
