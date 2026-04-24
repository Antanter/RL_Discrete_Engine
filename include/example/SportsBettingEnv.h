#ifndef SPORTS_BET_ENV_H
#define SPORTS_BET_ENV_H

#include "example/ExampleTypes.h"
#include "core/CoreTypes.h"
#include "core/Environment.h"
#include "core/ParserCSV.h"

#include <string>
#include <vector>

class SportsBettingEnvironment final : public IEnvironment<BettingObservation, BettingAction, BettingInfo> {
    private:
    std::vector<MatchRecord> _matches;
    BettingEnv_Config _cfg;

    std::vector<size_t> _order;
    size_t _current_pos = 0;
    double _bankroll = 0.0;

    const MatchRecord& current_match() const;
    BettingObservation make_observation() const;

    static double odds_for(const MatchRecord& m, BetSide side);
    static bool outcome_matches(const MatchRecord& m, BetSide side);

    BettingInfo make_info(const MatchRecord& m, BetSide chosen_side, double stake_used, double selected_odds, bool valid_bet, bool won, double bankroll_before, double bankroll_after) const;

    static std::vector<MatchRecord> table_to_matches(const Table& table, const BettingEnv_Config& cfg);

    static const std::string& get_required(const Row& row, const std::vector<std::string>& names);

    static std::string get_optional(const Row& row, const std::vector<std::string>& names, const std::string& fallback = "");

    static int parse_int(const std::string& s, const std::string& field_name);
    static double parse_double(const std::string& s, const std::string& field_name);
    static bool parse_bool(const std::string& s, const std::string& field_name);

    public:
    SportsBettingEnvironment(std::vector<MatchRecord> matches, BettingEnv_Config cfg = {});
    static SportsBettingEnvironment from_csv(const std::string& path, BettingEnv_Config cfg = {});

    ResetResult<BettingObservation, BettingInfo> reset(size_t seed = 0) override;
    StepResult<BettingObservation, BettingAction, BettingInfo> step(const BettingAction& action) override;
    std::string name() const override;
};

#endif