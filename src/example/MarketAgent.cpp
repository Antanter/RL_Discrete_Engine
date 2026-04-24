#include "example/MarketAgent.h"
#include "example/ExampleTypes.h"

#include <algorithm>
#include <array>
#include <cmath>

MarketAgent::MarketAgent(MarketAgent_Config cfg) : _cfg(cfg) {}

void MarketAgent::begin_episode(const BettingObservation&) {
    _episode_reward = 0.0;
    _episode_steps = 0;
    _loss_streak = 0;
}

std::string MarketAgent::name() const {
    return "MarketAgent";
}

bool MarketAgent::valid_odds(double x) {
    return std::isfinite(x) && x > 1.0;
}

double MarketAgent::clamp(double x, double lo, double hi) {
    return std::max(lo, std::min(x, hi));
}

BettingAction MarketAgent::act(const BettingObservation& obs) {
    BettingAction action{.side = BetSide::Pass, .stake = 0.0};

    if (obs.bankroll < _cfg.min_bankroll_to_bet || !valid_odds(obs.odds_home) || !valid_odds(obs.odds_away) || !valid_odds(obs.odds_draw)) {
        return action;
    }

    const std::array<double, 3> odds = {obs.odds_home, obs.odds_away, obs.odds_draw};

    std::array<double, 3> inv = {1.0 / odds[0], 1.0 / odds[1], 1.0 / odds[2]};

    const double z = inv[0] + inv[1] + inv[2];
    if (!(z > 0.0) || !std::isfinite(z)) {
        return action;
    }

    std::array<double, 3> p = {inv[0] / z, inv[1] / z, inv[2] / z};
    std::array<int, 3> idx = {0, 1, 2};

    std::sort(idx.begin(), idx.end(), [&](int a, int b) { return p[a] > p[b]; });

    const int best = idx[0];
    const int second = idx[1];

    const double best_prob = p[best];
    const double second_prob = p[second];
    const double confidence_gap = best_prob - second_prob;
    const double best_odds = odds[best];

    if ((_cfg.avoid_draws && best == 2) || (best_prob < _cfg.min_market_prob) || (confidence_gap < _cfg.min_confidence_gap) || (best_odds > _cfg.max_odds_to_bet)) {
        return action;
    }

    double t = clamp((confidence_gap - _cfg.min_confidence_gap) / (1.0 - _cfg.min_confidence_gap), 0.0, 1.0);

    double stake_fraction = _cfg.base_stake_fraction + t * (_cfg.max_stake_fraction - _cfg.base_stake_fraction);
    stake_fraction *= 1.0 / (1.0 + _cfg.loss_streak_penalty * _loss_streak);
    stake_fraction = clamp(stake_fraction, 0.0, _cfg.max_stake_fraction);

    double stake = obs.bankroll * stake_fraction;
    stake = clamp(stake, 0.0, obs.bankroll);

    if (stake < _cfg.min_bankroll_to_bet) {
        return action;
    }

    switch (best) {
        case 0: action.side = BetSide::Home; break;
        case 1: action.side = BetSide::Away; break;
        case 2: action.side = BetSide::Draw; break;
        default: action.side = BetSide::Pass; break;
    }

    action.stake = stake;
    return action;
}

void MarketAgent::observe(const BettingObservation&, const BettingAction& act, const StepResult<BettingObservation, BettingAction, BettingInfo>& step_res) {
    _episode_reward += step_res.reward;
    ++_episode_steps;

    if (act.side == BetSide::Pass || act.stake <= 0.0) return;
    _loss_streak += (step_res.reward < 0.0) ? +1 : 0;
}
