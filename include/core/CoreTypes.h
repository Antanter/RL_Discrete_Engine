#ifndef CORETYPES_H
#define CORETYPES_H

#include <cstddef>

/// @brief Result of the enviroment reset.
template <class Obs, class Info>
struct ResetResult {
    Obs obs;            ///< Observation after reset.
    Info info;          ///< Information after reset.
};

/// @brief Result of the enviroment step.
template <class Obs, class Act, class Info>
struct StepResult {
    Obs obs;            ///< Observation after step.
    double reward;      ///< Reward of step.
    bool terminated;    ///< If is enviroment terminated after step.
    bool truncated;     ///< If is truncated terminated after step.
    Info info;          ///< Information after step.
};


/// @brief Configurations of the runner.
struct RunnerConfig {
    std::size_t max_steps;      ///< Max number of steps in the episode runner will execute.
    std::size_t seed;           ///< Random seed of the runner.
};

/// @brief Context of the runner during the run.
struct RunContext {
    std::size_t last_steps = 0;              ///< Overall number of episodes.
    double last_return = 0.0;            ///< Total reward for the episode.
    bool last_terminated = false;            ///< If episode is terminated.
    bool last_truncated = false;             ///< If episode is truncated.
    bool last_forced_truncation = false;     ///< If episode is forcely truncated.

    std::size_t curr_episode_idx;    ///< Current episode index.
    std::size_t curr_step_idx;       ///< Current step index.

    std::size_t ovrl_steps = 0;
    double ovrl_return = 0;
    std::size_t ovrl_episodes = 0;           ///< Overall number of episodes.
    std::size_t ovrl_terminated = 0;         ///< Number of terminations during evaliation
    std::size_t ovrl_truncated = 0;          ///< Number of truncations during evaliation.
    std::size_t ovrl_forced_truncation = 0;  ///< Number of forced truncations during evaliation.
};


#endif