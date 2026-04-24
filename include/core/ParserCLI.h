#ifndef PARSERCLI_H
#define PARSERCLI_H

#include "example/ExampleTypes.h"

#include <string>


/// @brief A simple CL arguments parser. Static, to parse the arguments call parse_args()
class CliParser {
    private:
    static std::string take_value(int& i, int argc, char** argv, const std::string& flag);

    static AgentKind parse_agent_kind(const std::string& raw);
    static LoggerKind parse_logger_kind(const std::string& raw);
    static OnlineStatKind parse_online_stat_kind(const std::string& raw);

    static void validate(const ExampleCLI& opts);

    public:
    CliParser() = delete;

    /// @brief Parses arguments and returns the structure containing the parsed values.
    static ExampleCLI parse_args(int argc, char** argv);
    /// @brief Prints predefined help.
    static void print_help(const char* program_name, const ExampleCLI& defaults = ExampleCLI{});
};


#endif