#ifndef COLLECTORS_H
#define COLLECTORS_H

#include "core/Callback.h"
#include "core/CoreTypes.h"
#include "stats/Loggers.h"
#include "stats/StatsTypes.h"
#include <memory>
#include <vector>


template<class Obs, class Act, class Info>
class Collector final : public ICallback<Obs, Act, Info> {
    private:
    EpisodeRecord _cur{};
    std::vector<EpisodeRecord> _ep;
    EvalReport _rep{};

    std::vector<std::unique_ptr<IOnlineStats<double>>> _online_stats;
    std::vector<ILogger<Obs, Act, Info>*> _loggers;

    public:
    void reg_online_stats(std::unique_ptr<IOnlineStats<double>> online_stats);
    void reg_logger(ILogger<Obs, Act, Info>* logger);

    inline const EvalReport& report() const { return _rep; }
    inline const std::vector<EpisodeRecord>& episodes() const { return _ep; }

    void on_episode_begin(const RunContext& ctx) override;
    void on_after_step(const RunContext& ctx, const Obs& obs, const Act& act, const StepResult<Obs, Act, Info>& res) override;
    void on_episode_end(const RunContext& ctx) override;
    void on_eval_end(const RunContext& ctx) override;
};

template<class Obs, class Act, class Info>
void Collector<Obs, Act, Info>::reg_online_stats(std::unique_ptr<IOnlineStats<double>> online_stats) {
    _online_stats.push_back(std::move(online_stats));
}

template<class Obs, class Act, class Info>
void Collector<Obs, Act, Info>::reg_logger(ILogger<Obs, Act, Info>* logger) {
    _loggers.push_back(logger);
}

template<class Obs, class Act, class Info>
void Collector<Obs, Act, Info>::on_episode_begin(const RunContext& ctx) {
    _cur = {};
    _cur.episode_idx = ctx.curr_episode_idx;
}

template<class Obs, class Act, class Info>
void Collector<Obs, Act, Info>::on_after_step(const RunContext&, const Obs&, const Act&, const StepResult<Obs, Act, Info>& res) {
    ++_cur.steps;
    _cur.return_sum += res.reward;

    for (auto& stat : _online_stats) {
        stat->add(res.reward);
    }
}

template<class Obs, class Act, class Info>
void Collector<Obs, Act, Info>::on_episode_end(const RunContext& ctx) {
    _cur.terminated = ctx.last_terminated;
    _cur.truncated = ctx.last_truncated;
    _cur.forced_truncation = ctx.last_forced_truncation;

    ++_rep.episodes;

    if (_cur.terminated) _rep.terminated_count++;
    if (_cur.truncated) _rep.truncated_count++;
    if (_cur.forced_truncation) _rep.forced_trunc_count++;

    _ep.push_back(_cur);
}

template<class Obs, class Act, class Info>
void Collector<Obs, Act, Info>::on_eval_end(const RunContext&) {
    for (auto& logger : _loggers) logger->write_stats(_online_stats);
}

#endif