#ifndef LOGGERS_H
#define LOGGERS_H

#include "core/Callback.h"
#include "core/Exception.h"
#include "stats/StatsTypes.h"

#include <filesystem>
#include <iostream>
#include <fstream>
#include <chrono>
#include <format>


inline std::string make_timestamp() {
    auto now = std::chrono::system_clock::now();
    return std::format("{:%Y-%m-%d_%H-%M-%S}", now);
}


template<class Obs, class Act, class Info>
struct ILogger : public ICallback<Obs, Act, Info> {
    protected:
    std::ostream& _out;

    ILogger(std::ostream& out = std::cout) : _out(out) {}

    public:
    virtual void write_stats(const std::vector<std::unique_ptr<IOnlineStats<double>>>&);
};

template<class Obs, class Act, class Info>
void ILogger<Obs, Act, Info>::write_stats(const std::vector<std::unique_ptr<IOnlineStats<double>>>& online_stats) {
    if (online_stats.size() == 0) return;

    _out << "\nStatistics:\n\n";
    for (const auto& stat : online_stats) {
        _out << "[" << stat->name() << "] " << stat->summary() << "\n";
    }
}


template<class Obs, class Act, class Info>
class CSVCallbackLogger final : public ILogger<Obs, Act, Info> {
    private:
    std::ofstream _file;

    public:
    CSVCallbackLogger(const std::string& path = "logs/log.txt");

    void on_after_step(const RunContext&, const Obs&, const Act&, const StepResult<Obs, Act, Info>&) override;
};

template<class Obs, class Act, class Info>
CSVCallbackLogger<Obs, Act, Info>::CSVCallbackLogger(const std::string& base_path) : ILogger<Obs, Act, Info>(_file) {
    std::filesystem::path p(base_path);

    std::string stem = p.stem().string();
    std::string ext = p.extension().string();
    if (ext.empty()) {
        ext = ".csv";
    }

    std::filesystem::path final_path = p.parent_path() / (stem + "_" + make_timestamp() + ext);

    if (!final_path.parent_path().empty()) {
        std::filesystem::create_directories(final_path.parent_path());
    }

    _file.open(final_path);
    if (!_file.is_open()) {
        throw CallbackException{"Can't open file " + final_path.string()};
    }

    _file << "episode,step,obs,action,reward,terminated,truncated\n";
}

template<class Obs, class Act, class Info>
void CSVCallbackLogger<Obs, Act, Info>::on_after_step(const RunContext& ctx, const Obs& obs, const Act& act, const StepResult<Obs, Act, Info>& res) {
    _file << ctx.curr_episode_idx << ',' << ctx.curr_step_idx << "," << obs << "," << act << "," << res.reward << ',' << (res.terminated ? 1 : 0) << ',' << (res.truncated ? 1 : 0) << std::endl;
}


template <class Obs, class Act, class Info>
class CLICallbackLogger final : public ILogger<Obs, Act, Info> {
    private:
    std::size_t _freq;

    public:
    CLICallbackLogger(const std::size_t _freq = 10);

    void on_episode_end(const RunContext& ctx) override;
};

template <class Obs, class Act, class Info>
CLICallbackLogger<Obs, Act, Info>::CLICallbackLogger(const std::size_t freq) : ILogger<Obs, Act, Info>(std::cout), _freq(freq) {}

template <class Obs, class Act, class Info>
void CLICallbackLogger<Obs, Act, Info>::on_episode_end(const RunContext& ctx) {
    if ((ctx.curr_episode_idx + 1) % _freq == 0) {
        std::cout << "ep=" << (ctx.curr_episode_idx + 1) << ", steps=" << ctx.ovrl_steps << ", return=" << ctx.ovrl_return << std::endl;
    }
}

#endif