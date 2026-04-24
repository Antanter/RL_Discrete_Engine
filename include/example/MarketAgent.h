

#ifndef MARKETAGENT_H
#define MARKETAGENT_H

#include "core/Agent.h"
#include "example/ExampleTypes.h"

#include <string>

class MarketAgent final : public IAgent<BettingObservation, BettingAction, BettingInfo> {
    private:
    static bool valid_odds(double x);
    static double clamp(double x, double lo, double hi);

    int _loss_streak = 0;
    double _episode_reward = 0.0;
    std::size_t _episode_steps = 0;

    MarketAgent_Config _cfg;
    
    public:
    MarketAgent(MarketAgent_Config cfg);
    std::string name() const override;

    void begin_episode(const BettingObservation& initial_obs) override;
    BettingAction act(const BettingObservation& obs) override;
    
    void observe(const BettingObservation& obs, const BettingAction& act, const StepResult<BettingObservation, BettingAction, BettingInfo>& step_res) override;
};

#endif