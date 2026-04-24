#ifndef AGENT_H
#define AGENT_H

#include "core/CoreTypes.h"
#include <string>

/// @brief General class for agents.
template <class Obs, class Act, class Info>
struct IAgent {
    virtual ~IAgent() = default;

    /// @brief Configurate the agent for the new episode.
    virtual void begin_episode(const Obs&) {}

    /// @brief Decide how agent will act based on observation.
    virtual Act act(const Obs& obs) = 0;

    /// @brief Observe the data from the enviroment.
    virtual void observe(const Obs&, const Act&, const StepResult<Obs, Act, Info>&) {}

    /// @brief Completes the episode for the agent.
    virtual void end_episode() {}
    
    /// @brief Return the name of the agent.
    virtual std::string name() const = 0;
};

#endif