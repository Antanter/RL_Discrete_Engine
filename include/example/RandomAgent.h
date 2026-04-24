#ifndef RANDOMAGENT_H
#define RANDOMAGENT_H

#include "example/ExampleTypes.h"
#include "core/Agent.h"

class RandomAgent final : public IAgent<BettingObservation, BettingAction, BettingInfo> {
    private:
    RandomAgent_Config _cfg;

    public:
    RandomAgent(RandomAgent_Config cfg);
    std::string name() const override;
    
    BettingAction act(const BettingObservation& obs) override;
};

#endif