#ifndef EXAMPLETYPES_H
#define EXAMPLETYPES_H

#include "core/CoreTypes.h"

#include <string>
#include <vector>
#include <ostream>


enum class BetSide { Pass, Home, Away, Draw };
inline const char* to_string(BetSide side) {
    switch (side) {
        case BetSide::Pass: return "Pass";
        case BetSide::Home: return "Home";
        case BetSide::Away: return "Away";
        case BetSide::Draw: return "Draw";
    }

    return "Unknown";
}

struct BettingAction {
    BetSide side = BetSide::Pass;
    double stake = 1.0;
};

inline std::ostream& operator<<(std::ostream& os, const BettingAction& act) {
    os << '(' << to_string(act.side) << ';' << act.stake << ')';
    return os;
}

struct MatchRecord {
    int season = 0;
    std::string date;

    int home_id = -1;
    int away_id = -1;

    double odds_home = 0.0;
    double odds_away = 0.0;
    double odds_draw = 0.0;

    bool home_win = false;
    bool away_win = false;
    bool draw = false;
};

struct BettingObservation {
    size_t match_index = 0;
    size_t matches_left = 0;

    double bankroll = 0.0;

    int season = 0;
    std::string date;

    int home_id = -1;
    int away_id = -1;

    double odds_home = 0.0;
    double odds_away = 0.0;
    double odds_draw = 0.0;
};

inline std::ostream& operator<<(std::ostream& os, const BettingObservation& obs) {
    os << '(' << obs.match_index << ';' << obs.matches_left << ';' << obs.bankroll << ';' << obs.season << ';' << obs.date << ';' << obs.home_id << ';' << obs.away_id << ')';
    return os;
}

struct BettingInfo {
    size_t match_index = 0;

    int season = 0;
    std::string date;

    int home_id = -1;
    int away_id = -1;

    bool home_win = false;
    bool away_win = false;
    bool draw = false;

    BetSide chosen_side = BetSide::Pass;
    double stake_used = 0.0;
    double selected_odds = 0.0;

    bool valid_bet = true;
    bool won = false;

    double bankroll_before = 0.0;
    double bankroll_after = 0.0;
};

struct BettingEnv_Config {
    double initial_bankroll = 100.0;
    bool shuffle_each_episode = false;
    bool end_on_bankruptcy = true;
    bool drop_matches_without_odds = true;
    double min_valid_odds = 1.01;
};



struct RandomAgent_Config {
    double action_prob = 0.9;
};

struct MarketAgent_Config {
    double base_stake_fraction = 0.02;
    double max_stake_fraction = 0.08;
    double min_bankroll_to_bet = 1.0;

    double min_market_prob = 0.42;
    double min_confidence_gap = 0.08;
    double max_odds_to_bet = 2.40;

    double loss_streak_penalty = 0.20;
    bool avoid_draws = false;
};



enum class AgentKind { Random, Market };
inline std::string to_string(AgentKind kind) {
    switch (kind) {
        case AgentKind::Random: return "random";
        case AgentKind::Market: return "market";
    }

    return "unknown";
}


enum class LoggerKind { CSV, CLI };
inline std::string to_string(LoggerKind kind) {
    switch (kind) {
        case LoggerKind::CSV: return "csv";
        case LoggerKind::CLI: return "cli";
    }

    return "unknown";
}

inline std::string to_string(const std::vector<LoggerKind>& loggers) {
    if (loggers.empty()) return "none";
    std::string result;

    for (std::size_t i = 0; i < loggers.size(); ++i) {
        if (i > 0) result += ',';
        result += to_string(loggers[i]);
    }

    return result;
}


enum class OnlineStatKind { MeanVar, MinMax, EMA, Reservoir, ABC };
inline std::string to_string(OnlineStatKind kind) {
    switch (kind) {
        case OnlineStatKind::MeanVar: return "mean_var";
        case OnlineStatKind::MinMax: return "min_max";
        case OnlineStatKind::EMA: return "ema";
        case OnlineStatKind::Reservoir: return "reservoir";
        case OnlineStatKind::ABC: return "ABC";
    }

    return "unknown";
}

inline std::string to_string(const std::vector<OnlineStatKind>& stats) {
    if (stats.empty()) return "none";
    std::string result;

    for (std::size_t i = 0; i < stats.size(); ++i) {
        if (i > 0) result += ',';
        result += to_string(stats[i]);
    }

    return result;
}


struct ExampleCLI {
    std::string csv_path = "data/test_matches.csv";

    BettingEnv_Config env_cfg {
        .initial_bankroll = 100.0,
        .shuffle_each_episode = false,
        .end_on_bankruptcy = true,
        .drop_matches_without_odds = true,
        .min_valid_odds = 1.01
    };

    AgentKind agent_kind = AgentKind::Random;

    RandomAgent_Config random_config;
    MarketAgent_Config market_cfg;

    std::string log_path = "logs/eval.csv";

    std::vector<LoggerKind> loggers;
    std::vector<OnlineStatKind> online_stats;

    std::size_t episodes = 5;
    RunnerConfig runner_cfg {
        .max_steps = 250000,
        .seed = 42
    };

    bool help = false;
};


#endif