#ifndef RUN_H
#define RUN_H

#include "example/ExampleTypes.h"
#include "core/Environment.h"
#include "core/Agent.h"
#include "core/Callback.h"
#include "core/Runnable.h"
#include <memory>

class SportsBettingRunnable final : public IRunnable {
    using Obs = BettingObservation;
    using Act = BettingAction;
    using Info = BettingInfo;

    private:
    std::unique_ptr<IEnvironment<Obs, Act, Info>> env;
    std::unique_ptr<IAgent<Obs, Act, Info>> agent;
    OnCallbackList<Obs, Act, Info> callbacks;

    public:
    SportsBettingRunnable(const ExampleCLI& opts);
    void run(const RunnerConfig& cfg, int episodes) override;
};

#endif