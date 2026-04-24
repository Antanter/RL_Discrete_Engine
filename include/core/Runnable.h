#ifndef RUNNABLE_H
#define RUNNABLE_H

#include "core/CoreTypes.h"
#include "example/ExampleTypes.h"

#include <memory>

/// @brief Interface for implementation of run().
struct IRunnable {
    virtual void run(const RunnerConfig& cfg, int episodes) = 0;
    virtual ~IRunnable() = default;
};

/// @brief Used to create a unique pointer, which points to your defined runnable.
std::unique_ptr<IRunnable> make_runnable(const ExampleCLI& opts);

#endif