/// @file Runner.h
/// @brief Runner for executing episodes in the environment.

#ifndef RUNNER_H
#define RUNNER_H

#include "core/Agent.h"
#include "core/CoreTypes.h"
#include "core/Callback.h"
#include "core/Environment.h"

#include <cstddef>
#include <cstdio>
#include <utility>


/// @brief Executes interactions between the enviroment and agent.
template<class Obs, class Act, class Info>
class Runner {
    private:
    RunnerConfig _cfg;

    /// @brief Executes a single episode of the eviroment-agent interaction.
    /// @param env Environment instance.
    /// @param agent Agent instance.
    /// @param cb Callback list. Likely has assigned callbacks.
    /// @param ctx Run contex.
    void run_episode(IEnvironment<Obs, Act, Info>& env, IAgent<Obs, Act, Info>& agent, OnCallbackList<Obs, Act, Info>& cb, RunContext& ctx);

    public:
    Runner(RunnerConfig cfg) : _cfg(cfg) {}

    /// @brief Executes a batch of enviroment-agent interactions.
    /// @param env Environment instance.
    /// @param agent Agent instance.
    /// @param episodes Number of episodes to simulate.
    /// @param cb Callback list. Likely has assigned callbacks.
    /// @param ctx Run contex
    void evaluate(IEnvironment<Obs, Act, Info>& env, IAgent<Obs, Act, Info>& agent, std::size_t episodes, OnCallbackList<Obs, Act, Info>& cb);
};


template<class Obs, class Act, class Info>
void Runner<Obs, Act, Info>::run_episode(IEnvironment<Obs, Act, Info>& env, IAgent<Obs, Act, Info>& agent, OnCallbackList<Obs, Act, Info>& cb, RunContext& ctx) {
    cb.on_episode_begin(ctx);

    ResetResult<Obs, Info> reset_res = env.reset(_cfg.seed);
    Obs obs = reset_res.obs;

    cb.on_reset(ctx, reset_res);
    agent.begin_episode(obs);

    if (_cfg.max_steps == 0) {
        ctx.last_truncated = true;
        ctx.last_forced_truncation = true;

        agent.end_episode();
        cb.on_episode_end(ctx);
    }

    for (std::size_t t = 0; t < _cfg.max_steps; ++t) {
        ctx.curr_step_idx = t;
        ++ctx.last_steps;
        
        cb.on_before_act(ctx, obs);
        const Act act = agent.act(obs);
        cb.on_after_act(ctx, obs, act);

        cb.on_before_step(ctx, obs, act);
        auto step_res = env.step(act);
        cb.on_after_step(ctx, obs, act, step_res);

        ctx.last_return += step_res.reward;

        agent.observe(obs, act, step_res);

        obs = std::move(step_res.obs);
        if (step_res.terminated || step_res.truncated) {
            ctx.last_forced_truncation = false;
            ctx.last_terminated = step_res.terminated;
            ctx.last_truncated = step_res.truncated;

            agent.end_episode();
            cb.on_episode_end(ctx);

            return;
        }
    }
    
    ctx.last_truncated = true;
    ctx.last_forced_truncation = true;
    
    agent.end_episode();
    cb.on_episode_end(ctx);
}

template<class Obs, class Act, class Info>
void Runner<Obs, Act, Info>::evaluate(IEnvironment<Obs, Act, Info>& env, IAgent<Obs, Act, Info>& agent, std::size_t episodes, OnCallbackList<Obs, Act, Info>& cb) {
    RunContext ctx{};

    cb.on_eval_begin(ctx);

    for (std::size_t i = 0; i < episodes; ++i) {
        ctx.curr_episode_idx = i;

        run_episode(env, agent, cb, ctx);

        if (ctx.last_terminated) ctx.ovrl_terminated++;
        if (ctx.last_truncated) ctx.ovrl_truncated++;
        if (ctx.last_forced_truncation) ctx.ovrl_forced_truncation++;

        ctx.ovrl_steps += ctx.last_steps;
        ctx.ovrl_return += ctx.last_return;

        ctx.last_return = 0;
        ctx.last_forced_truncation = 0;
        ctx.last_steps = 0;
        ctx.last_terminated = 0;
        ctx.last_truncated = 0;
    }

    cb.on_eval_end(ctx);
}

#endif