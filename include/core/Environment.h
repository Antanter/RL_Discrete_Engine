#ifndef ENV_H
#define ENV_H

#include "core/CoreTypes.h"

#include <string>

/// @brief General class for enviroments.
template <class Obs, class Act, class Info>
struct IEnvironment {
    virtual ~IEnvironment() = default;

    /// @brief Reset the enviroment. Return a reset result, new observation and information.
    /// @param seed Seed to use in the enviroment.
    virtual ResetResult<Obs, Info> reset(size_t seed = 0) = 0;

    /// @brief Make a step. Return a step result, new observation, reward, teminated/truncated and inormation.
    /// @param action Action to execute.
    virtual StepResult<Obs, Act, Info> step(const Act& action) = 0;

    /// @brief Return the name of enviroment.
    virtual std::string name() const = 0;
};

#endif