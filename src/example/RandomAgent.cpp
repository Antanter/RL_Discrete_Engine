#include "example/RandomAgent.h"
#include "example/ExampleTypes.h"

#include <ctime>

RandomAgent::RandomAgent(RandomAgent_Config cfg) : _cfg(cfg) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

std::string RandomAgent::name() const {
    return "RandomAgent";
}

BettingAction RandomAgent::act(const BettingObservation& obs) {
    BettingAction action{.side = BetSide::Pass, .stake = 0.0};

    int r = std::rand() % 4;
    if (r == 0) return action;
    if (r == 1) action.side = BetSide::Home;
    if (r == 2) action.side = BetSide::Away;
    if (r == 3) action.side = BetSide::Draw;

    double stake_proposal = obs.bankroll * _cfg.action_prob * ((std::rand() % 100) * 1.0 / 100.0);
    action.stake = std::min(std::max(1.0, stake_proposal), obs.bankroll);
    return action;
}
