
#include "core/Runner.h"
#include "example/Run.h"
#include "example/ExampleTypes.h"
#include "example/SportsBettingEnv.h"
#include "example/MarketAgent.h"
#include "example/RandomAgent.h"
#include "stats/Collectors.h"
#include "stats/Loggers.h"
#include "stats/StatsTypes.h"

#include <memory>

SportsBettingRunnable::SportsBettingRunnable(const ExampleCLI& opts) {
    env = std::make_unique<SportsBettingEnvironment>(SportsBettingEnvironment::from_csv(opts.csv_path, opts.env_cfg));

    switch (opts.agent_kind) {
        case AgentKind::Random: agent = std::make_unique<RandomAgent>(opts.random_config); break;
        case AgentKind::Market: agent = std::make_unique<MarketAgent>(opts.market_cfg); break;
        default: throw std::logic_error("Unhandled AgentKind");
    }
    
    auto collector = std::make_unique<Collector<Obs, Act, Info>>();

    for (auto kind : opts.loggers) {
        std::unique_ptr<ILogger<Obs, Act, Info>> logger;
        switch (kind) {
            case LoggerKind::CSV:
                logger = std::make_unique<CSVCallbackLogger<Obs, Act, Info>>(opts.log_path);
                collector->reg_logger(logger.get());
                callbacks.add(std::move(logger));
                break;
            case LoggerKind::CLI:
                logger = std::make_unique<CLICallbackLogger<Obs, Act, Info>>();
                collector->reg_logger(logger.get());
                callbacks.add(std::move(logger));
                break;
            default:
                throw std::logic_error("Unhandled LoggerKind");
        }
    }

    for (auto kind : opts.online_stats) {
        std::unique_ptr<IOnlineStats<double>> stats;
        switch (kind) {
            case OnlineStatKind::MeanVar:
                stats = std::make_unique<OnlineMeanVar<double>>();
                break;
            case OnlineStatKind::MinMax: 
                stats = std::make_unique<OnlineMinMax<double>>();
                break;
            case OnlineStatKind::EMA:
                stats = std::make_unique<EMA<double>>();
                break;
            case OnlineStatKind::Reservoir:
                stats = std::make_unique<ReservoirSampler<double>>();
                break;
            case OnlineStatKind::ABC:
                stats = std::make_unique<ABC<double>>();
                break;
            default:
                throw std::logic_error("Unhandled OnlineStatKind");
        }

        collector->reg_online_stats(std::move(stats));
    }

    callbacks.add(std::move(collector));
}

void SportsBettingRunnable::run(const RunnerConfig& cfg, int episodes) {
    Runner<Obs, Act, Info> runner(cfg);
    runner.evaluate(*env, *agent, episodes, callbacks);
}

std::unique_ptr<IRunnable> make_runnable(const ExampleCLI& opts) {
    return std::make_unique<SportsBettingRunnable>(opts);
}