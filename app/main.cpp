
#include <iostream>

#include "core/Exception.h"
#include "core/ParserCLI.h"
#include "core/Runnable.h"

int main(int argc, char** argv) {
    try {
        ExampleCLI opts = CliParser::parse_args(argc, argv);
        if (opts.help) {
            CliParser::print_help(argv[0]);
            return 0;
        }

        auto runnable = make_runnable(opts);
        runnable->run(opts.runner_cfg, opts.episodes);
    }

    catch (const Exception& e) {
        std::cerr << "Exception: " << e.message() << '\n';
        return 1;
    }

    catch (const std::exception& e) {
        std::cerr << "std::exception: " << e.what() << '\n';
        return 1;
    }
}