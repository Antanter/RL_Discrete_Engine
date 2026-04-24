#include "core/Exception.h"
#include "example/SportsBettingEnv.h"

#include <algorithm>
#include <random>

const MatchRecord& SportsBettingEnvironment::current_match() const {
    if (_current_pos >= _order.size()) throw EnvException("No current match available");
    return _matches[_order[_current_pos]];
}

BettingObservation SportsBettingEnvironment::make_observation() const {
    const auto& m = current_match();

    BettingObservation obs;
    obs.match_index = _current_pos;
    obs.matches_left = _order.size() - _current_pos;
    obs.bankroll = _bankroll;

    obs.season = m.season;
    obs.date = m.date;
    obs.home_id = m.home_id;
    obs.away_id = m.away_id;
    obs.odds_home = m.odds_home;
    obs.odds_away = m.odds_away;
    obs.odds_draw = m.odds_draw;

    return obs;
}

double SportsBettingEnvironment::odds_for(const MatchRecord& m, BetSide side) {
    switch (side) {
        case BetSide::Pass: return 0.0;
        case BetSide::Home: return m.odds_home;
        case BetSide::Away: return m.odds_away;
        case BetSide::Draw: return m.odds_draw;
    }
    throw EnvException("Unknown action type");
}

bool SportsBettingEnvironment::outcome_matches(const MatchRecord& m, BetSide side) {
    switch (side) {
        case BetSide::Pass: return false;
        case BetSide::Home: return m.home_win;
        case BetSide::Away: return m.away_win;
        case BetSide::Draw: return m.draw;
    }
    throw EnvException("Unknown action type");
}

BettingInfo SportsBettingEnvironment::make_info(const MatchRecord& m, BetSide chosen_side, double stake_used, double selected_odds, bool valid_bet, bool won, double bankroll_before, double bankroll_after) const {
    BettingInfo info;
    info.match_index = _current_pos;

    info.season = m.season;
    info.date = m.date;
    info.home_id = m.home_id;
    info.away_id = m.away_id;

    info.home_win = m.home_win;
    info.away_win = m.away_win;
    info.draw = m.draw;

    info.chosen_side = chosen_side;
    info.stake_used = stake_used;
    info.selected_odds = selected_odds;
    info.valid_bet = valid_bet;
    info.won = won;

    info.bankroll_before = bankroll_before;
    info.bankroll_after = bankroll_after;

    return info;
}

int SportsBettingEnvironment::parse_int(const std::string& s, const std::string& field_name) {
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) {
            throw EnvException("Invalid integer in field: " + field_name + " value='" + s + "'");
        }

        return v;
    }
    
    catch (...) {
        throw EnvException("Invalid integer in field: " + field_name + " value='" + s + "'");
    }
}

double SportsBettingEnvironment::parse_double(const std::string& s, const std::string& field_name) {
    try {
        size_t pos = 0;
        double v = std::stod(s, &pos);
        if (pos != s.size()) {
            throw EnvException("Invalid double in field: " + field_name + " value='" + s + "'");
        }

        return v;
    }
    
    catch (...) {
        throw EnvException("Invalid double in field: " + field_name + " value='" + s + "'");
    }
}

bool SportsBettingEnvironment::parse_bool(const std::string& s, const std::string& field_name) {
    std::string t;
    t.reserve(s.size());
    for (char c : s) {
        t.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }

    if (t == "1" || t == "true" || t == "yes") return true;
    if (t == "0" || t == "false" || t == "no") return false;

    throw EnvException("Invalid bool in field: " + field_name + " value='" + s + "'");
}

const std::string& SportsBettingEnvironment::get_required(const Row& row, const std::vector<std::string>& names) {
    for (const auto& name : names) {
        if (row.has(name)) {
            return row.at(name);
        }
    }

    std::string msg = "Missing required column. Tried: ";
    for (size_t i = 0; i < names.size(); ++i) {
        msg += names[i];
        if (i + 1 < names.size()) msg += ", ";
    }

    throw EnvException(msg);
}

std::string SportsBettingEnvironment::get_optional(const Row& row, const std::vector<std::string>& names, const std::string& fallback) {
    for (const auto& name : names) {
        if (row.has(name)) {
            return row.at(name);
        }
    }

    return fallback;
}

std::vector<MatchRecord> SportsBettingEnvironment::table_to_matches(const Table& table, const BettingEnv_Config& cfg) {
    std::vector<MatchRecord> matches;
    matches.reserve(table.row_count());

    for (const Row& row : table.rows()) {
        MatchRecord m;

        m.season = parse_int(get_required(row, {"season"}), "season");
        m.date = get_required(row, {"date"});
        m.home_id = parse_int(get_required(row, {"home_id"}), "home_id");
        m.away_id = parse_int(get_required(row, {"away_id"}), "away_id");

        m.odds_home = parse_double(get_required(row, {"odds_home"}), "odds_home");
        m.odds_away = parse_double(get_required(row, {"odds_away"}), "odds_away");
        m.odds_draw = parse_double(get_required(row, {"odds_draw"}), "odds_draw");

        m.home_win = parse_bool(get_required(row, {"home_win"}), "home_win");
        m.away_win = parse_bool(get_required(row, {"away_win"}), "away_win");
        m.draw = parse_bool(get_required(row, {"draw"}), "draw");

        if (cfg.drop_matches_without_odds) {
            if (m.odds_home <= 0.0 || m.odds_away <= 0.0 || m.odds_draw <= 0.0) {
                continue;
            }
        }

        matches.push_back(std::move(m));
    }

    return matches;
}

SportsBettingEnvironment::SportsBettingEnvironment(std::vector<MatchRecord> matches, BettingEnv_Config cfg) : _matches(std::move(matches)), _cfg(cfg) {
    if (_matches.empty()) {
        throw EnvException("Empty dataset in the sports betting environment");
    }

    _order.resize(_matches.size());
    std::iota(_order.begin(), _order.end(), size_t{0});
}

SportsBettingEnvironment SportsBettingEnvironment::from_csv(const std::string& path, BettingEnv_Config cfg) {
    Table table;
    Parser::parse_file(path, table, true);

    auto matches = table_to_matches(table, cfg);
    return SportsBettingEnvironment(std::move(matches), cfg);
}

ResetResult<BettingObservation, BettingInfo> SportsBettingEnvironment::reset(size_t seed) {
    _bankroll = _cfg.initial_bankroll;
    _current_pos = 0;

    std::iota(_order.begin(), _order.end(), size_t{0});

    if (_cfg.shuffle_each_episode) {
        std::mt19937_64 rng;
        if (seed == 0) {
            std::random_device rd;
            rng.seed(rd());
        }
        
        else {
            rng.seed(seed);
        }

        std::shuffle(_order.begin(), _order.end(), rng);
    }

    const auto& m = current_match();
    return ResetResult<BettingObservation, BettingInfo>{
        make_observation(),
        make_info(m, BetSide::Pass, 0.0, 0.0, true, false, _bankroll, _bankroll)
    };
}

StepResult<BettingObservation, BettingAction, BettingInfo> SportsBettingEnvironment::step(const BettingAction& action) {
    if (_current_pos >= _order.size()) {
        throw EnvException("step() called after episode is finished");
    }

    const auto& m = current_match();

    const double bankroll_before = _bankroll;
    double bankroll_after = _bankroll;

    double stake = action.stake;
    if (stake < 0.0) stake = 0.0;
    if (stake > _bankroll) stake = _bankroll;

    bool valid_bet = true;
    bool won = false;
    double selected_odds = 0.0;
    double reward = 0.0;

    if (action.side != BetSide::Pass && stake > 0.0) {
        selected_odds = odds_for(m, action.side);

        if (selected_odds < _cfg.min_valid_odds) {
            valid_bet = false;
            reward = 0.0;
        }
        
        else {
            won = outcome_matches(m, action.side);
            reward = won ? stake * (selected_odds - 1.0) : -stake;
            bankroll_after += reward;
        }
    }

    _bankroll = bankroll_after;
    ++_current_pos;

    bool terminated = (_current_pos >= _order.size());
    bool truncated = (_cfg.end_on_bankruptcy && _bankroll <= 5.0);

    BettingObservation next_obs{};
    if (!(terminated || truncated)) {
        next_obs = make_observation();
    }

    BettingInfo info = make_info(
        m, action.side, stake, selected_odds, valid_bet, won, bankroll_before, bankroll_after
    );

    return StepResult<BettingObservation, BettingAction, BettingInfo>{
        next_obs, reward, terminated, truncated, info
    };
}

std::string SportsBettingEnvironment::name() const {
    return "sports_betting_environment";
}