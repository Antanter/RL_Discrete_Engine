#include "core/ParserCLI.h"
#include "core/Exception.h"
#include "example/ExampleTypes.h"

#include <iostream>
#include <sstream>
#include <string_view>
#include <type_traits>
#include <optional>


template <typename T>
T parse_number(const std::string& raw, std::string_view flag) {
    if constexpr (std::is_unsigned_v<T>) {
        if (!raw.empty() && raw.front() == '-') {
            throw ParsingException("Invalid numeric value for '" + std::string(flag) + "': '" + raw + "'");
        }
    }

    std::istringstream iss(raw);
    T value{};
    iss >> value;

    if (!iss || !iss.eof()) {
        throw ParsingException("Invalid numeric value for '" + std::string(flag) + "': '" + raw + "'");
    }

    return value;
}

std::string CliParser::take_value(int& i, int argc, char** argv, const std::string& flag) {
    if (i + 1 >= argc) {
        throw ParsingException("Missing value after argument '" + flag + "'");
    }

    return argv[++i];
}

AgentKind CliParser::parse_agent_kind(const std::string& raw) {
    if (raw == "random") return AgentKind::Random;
    if (raw == "market") return AgentKind::Market;

    throw ParsingException("Unknown agent kind: '" + raw + "'. Expected: random | market");
}

LoggerKind CliParser::parse_logger_kind(const std::string& raw) {
    if (raw == "csv") return LoggerKind::CSV;
    if (raw == "cli") return LoggerKind::CLI;

    throw ParsingException("Unknown logger kind: '" + raw + "'. Expected: none | csv");
}

OnlineStatKind CliParser::parse_online_stat_kind(const std::string& raw) {
    if (raw == "mean_var") return OnlineStatKind::MeanVar;
    if (raw == "min_max") return OnlineStatKind::MinMax;
    if (raw == "ema") return OnlineStatKind::EMA;
    if (raw == "reservoir") return OnlineStatKind::Reservoir;
    if (raw == "abc") return OnlineStatKind::ABC;

    throw ParsingException("Unknown stat kind: '" + raw + "'. Expected: mean_var | min_max | ema | reservoir");
}

void CliParser::print_help(const char* program_name, const ExampleCLI& d) {
    std::cout
        << "Usage:\n"
        << "  " << program_name << " [options]\n\n"

        << "General:\n"
        << "  --help\n"
        << "  --csv PATH                         Default: " << d.csv_path << "\n"
        << "  --episodes N                       Default: " << d.episodes << "\n"
        << "  --max-steps N                      Default: " << d.runner_cfg.max_steps << "\n"
        << "  --seed N                           Default: " << d.runner_cfg.seed << "\n\n"

        << "Environment:\n"
        << "  --initial-bankroll X               Default: " << d.env_cfg.initial_bankroll << "\n"
        << "  --shuffle-each-episode             Default: " << std::boolalpha << d.env_cfg.shuffle_each_episode << "\n"
        << "  --no-shuffle-each-episode\n"
        << "  --end-on-bankruptcy                Default: " << std::boolalpha << d.env_cfg.end_on_bankruptcy << "\n"
        << "  --no-end-on-bankruptcy\n"
        << "  --drop-matches-without-odds        Default: " << std::boolalpha << d.env_cfg.drop_matches_without_odds << "\n"
        << "  --no-drop-matches-without-odds\n"
        << "  --min-valid-odds X                 Default: " << d.env_cfg.min_valid_odds << "\n\n"

        << "Agent:\n"
        << "  --agent random|market              Default: " << to_string(d.agent_kind) << "\n"
        << "  --random-action-probability X      Default: " << d.random_config.action_prob << "\n"
        << "  --base-stake-fraction X            Default: " << d.market_cfg.base_stake_fraction << "\n"
        << "  --max-stake-fraction X             Default: " << d.market_cfg.max_stake_fraction << "\n"
        << "  --min-market-prob X                Default: " << d.market_cfg.min_market_prob << "\n"
        << "  --min-confidence-gap X             Default: " << d.market_cfg.min_confidence_gap << "\n"
        << "  --max-odds-to-bet X                Default: " << d.market_cfg.max_odds_to_bet << "\n"
        << "  --avoid-draws                      Default: " << std::boolalpha << d.market_cfg.avoid_draws << "\n"
        << "  --allow-draws\n\n"

        << "Logging:\n"
        << "  --logger csv|cli                   Default: " << to_string(d.loggers) << "\n"
        << "  --log-path PATH                    Default: " << d.log_path << "\n\n"

        << "Stats:\n"
        << "  --stats mean-var|minmax|ema|reservoir  Default: " << to_string(d.online_stats) << "\n\n"

        << "Examples:\n"
        << "  " << program_name << " --agent random --episodes 10\n"
        << "  " << program_name << " --agent market --log-path logs/market_eval.csv\n";
}

void CliParser::validate(const ExampleCLI& opts) {
    if (opts.episodes == 0) {
        throw ParsingException("--episodes must be > 0");
    }
    if (opts.runner_cfg.max_steps == 0) {
        throw ParsingException("--max-steps must be > 0");
    }
    if (opts.env_cfg.initial_bankroll <= 0.0) {
        throw ParsingException("--initial-bankroll must be > 0");
    }
    if (opts.env_cfg.min_valid_odds < 1.0) {
        throw ParsingException("--min-valid-odds must be >= 1.0");
    }
    if (opts.random_config.action_prob < 0.0 || opts.random_config.action_prob > 1.0) {
        throw ParsingException("--random-action-probability must be in [0, 1]");
    }
}

ExampleCLI CliParser::parse_args(int argc, char** argv) {
    ExampleCLI opts;

    auto read_value = [&](const std::string& arg, int& i, std::string_view flag) -> std::optional<std::string> {
        if (arg == flag) {
            return take_value(i, argc, argv, std::string(flag));
        }

        const std::string prefix = std::string(flag) + "=";
        if (arg.rfind(prefix, 0) == 0) {
            return arg.substr(prefix.size());
        }

        return std::nullopt;
    };

    auto consume = [&](const std::string& arg, int& i, std::string_view flag, auto&& setter) -> bool {
        if (auto v = read_value(arg, i, flag)) {
            setter(*v);
            return true;
        }

        return false;
    };

    auto set_bool = [&](const std::string& arg, std::string_view flag, bool value, bool& target) -> bool {
        if (arg == flag) {
            target = value;
            return true;
        }

        return false;
    };

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg == "--help" || arg == "-h") {
            opts.help = true;
            break;
        }

        if (consume(arg, i, "--csv", [&](const std::string& v) { opts.csv_path = v; })) continue;
        if (consume(arg, i, "--episodes", [&](const std::string& v) { opts.episodes = parse_number<std::size_t>(v, "--episodes"); })) continue;
        if (consume(arg, i, "--max-steps", [&](const std::string& v) { opts.runner_cfg.max_steps = parse_number<std::size_t>(v, "--max-steps"); })) continue;
        if (consume(arg, i, "--seed", [&](const std::string& v) { opts.runner_cfg.seed = parse_number<unsigned>(v, "--seed"); })) continue;

        if (consume(arg, i, "--initial-bankroll", [&](const std::string& v) { opts.env_cfg.initial_bankroll = parse_number<double>(v, "--initial-bankroll"); })) continue;
        if (consume(arg, i, "--min-valid-odds", [&](const std::string& v) { opts.env_cfg.min_valid_odds = parse_number<double>(v, "--min-valid-odds"); })) continue;

        if (consume(arg, i, "--agent", [&](const std::string& v) { opts.agent_kind = parse_agent_kind(v); })) continue;
        if (consume(arg, i, "--random-action-probability", [&](const std::string& v) { opts.random_config.action_prob = parse_number<double>(v, "--random-action-probability"); })) continue;
        if (consume(arg, i, "--base-stake-fraction", [&](const std::string& v) { opts.market_cfg.base_stake_fraction = parse_number<double>(v, "--base-stake-fraction"); })) continue;
        if (consume(arg, i, "--max-stake-fraction", [&](const std::string& v) { opts.market_cfg.max_stake_fraction = parse_number<double>(v, "--max-stake-fraction"); })) continue;
        if (consume(arg, i, "--min-market-prob", [&](const std::string& v) { opts.market_cfg.min_market_prob = parse_number<double>(v, "--min-market-prob"); })) continue;
        if (consume(arg, i, "--min-confidence-gap", [&](const std::string& v) { opts.market_cfg.min_confidence_gap = parse_number<double>(v, "--min-confidence-gap"); })) continue;
        if (consume(arg, i, "--max-odds-to-bet", [&](const std::string& v) { opts.market_cfg.max_odds_to_bet = parse_number<double>(v, "--max-odds-to-bet"); })) continue;

        if (consume(arg, i, "--logger", [&](const std::string& v) {
            std::istringstream ss(v);
            std::string token;
            while (std::getline(ss, token, ',')) {
                opts.loggers.push_back(parse_logger_kind(token));
            }
        })) continue;
        if (consume(arg, i, "--log-path", [&](const std::string& v) { opts.log_path = v; })) continue;

        if (consume(arg, i, "--stats", [&](const std::string& v) {
            std::istringstream ss(v);
            std::string token;
            while (std::getline(ss, token, ',')) {
                opts.online_stats.push_back(parse_online_stat_kind(token));
            }
        })) continue;

        if (set_bool(arg, "--shuffle-each-episode", true,  opts.env_cfg.shuffle_each_episode)) continue;
        if (set_bool(arg, "--no-shuffle-each-episode", false, opts.env_cfg.shuffle_each_episode)) continue;
        if (set_bool(arg, "--end-on-bankruptcy", true,  opts.env_cfg.end_on_bankruptcy)) continue;
        if (set_bool(arg, "--no-end-on-bankruptcy", false, opts.env_cfg.end_on_bankruptcy)) continue;
        if (set_bool(arg, "--drop-matches-without-odds", true,  opts.env_cfg.drop_matches_without_odds)) continue;
        if (set_bool(arg, "--no-drop-matches-without-odds", false, opts.env_cfg.drop_matches_without_odds)) continue;
        if (set_bool(arg, "--avoid-draws", true,  opts.market_cfg.avoid_draws)) continue;
        if (set_bool(arg, "--allow-draws", false, opts.market_cfg.avoid_draws)) continue;

        throw ParsingException("Unknown argument: '" + arg + "'");
    }

    if (!opts.help) {
        validate(opts);
    }

    return opts;
}
