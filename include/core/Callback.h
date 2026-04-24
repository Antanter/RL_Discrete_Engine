#ifndef CALLBACK_H
#define CALLBACK_H

#include "core/CoreTypes.h"
#include "core/Exception.h"

#include <memory>
#include <vector>

/// @brief Interface for all callback classes.
template<class Obs, class Act, class Info>
struct ICallback {
    virtual ~ICallback() = default;

    virtual void on_episode_begin(const RunContext&) {}
    virtual void on_eval_begin(const RunContext&) {}
    virtual void on_episode_end(const RunContext&) {}
    virtual void on_eval_end(const RunContext&) {}

    virtual void on_reset(const RunContext&, const ResetResult<Obs, Info>) {}
    virtual void on_before_act(const RunContext&, const Obs&) {}
    virtual void on_after_act(const RunContext&, const Obs&, const Act&) {}
    virtual void on_before_step(const RunContext&, const Obs&, const Act&) {}
    virtual void on_after_step(const RunContext&, const Obs&, const Act&, const StepResult<Obs, Act, Info>&) {}

    virtual void on_error(const RunContext&, const Exception&) {}
};

/// @brief A special callback class. Saves a pointers to any ICallback classes, and then calls them in the appropriate cases.
template<class Obs, class Act, class Info>
class OnCallbackList final : public ICallback<Obs, Act, Info> {
    private:
    std::vector<std::unique_ptr<ICallback<Obs, Act, Info>>> _clb;

    public:
    void add(std::unique_ptr<ICallback<Obs, Act, Info>>);

    void on_episode_begin(const RunContext&) override;
    void on_eval_begin(const RunContext&) override;
    void on_episode_end(const RunContext&) override;
    void on_eval_end(const RunContext&) override;

    void on_reset(const RunContext&, const ResetResult<Obs, Info>) override;
    void on_before_act(const RunContext&, const Obs&) override;
    void on_after_act(const RunContext&, const Obs&, const Act&) override;
    void on_before_step(const RunContext&, const Obs&, const Act&) override;
    void on_after_step(const RunContext&, const Obs&, const Act&, const StepResult<Obs, Act, Info>&) override;

    void on_error(const RunContext&, const Exception&) override;
};


/// @brief Subscribes the event class to callback.
template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::add(std::unique_ptr<ICallback<Obs, Act, Info>> new_callback) {
    _clb.emplace_back(std::move(new_callback));
}


template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_episode_begin(const RunContext& ctx) {
    for (auto& clb : _clb) clb->on_episode_begin(ctx);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_eval_begin(const RunContext& ctx) {
    for (auto& clb : _clb) clb->on_eval_begin(ctx);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_episode_end(const RunContext& ctx) {
    for (auto& clb : _clb) clb->on_episode_end(ctx);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_eval_end(const RunContext& ctx) {
    for (auto& clb : _clb) clb->on_eval_end(ctx);
}


template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_reset(const RunContext& ctx, const ResetResult<Obs, Info> res) {
    for (auto& clb : _clb) clb->on_reset(ctx, res);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_before_act(const RunContext& ctx, const Obs& obs) {
    for (auto& clb : _clb) clb->on_before_act(ctx, obs);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_after_act(const RunContext& ctx, const Obs& obs, const Act& act) {
    for (auto& clb : _clb) clb->on_after_act(ctx, obs, act);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_before_step(const RunContext& ctx, const Obs& obs, const Act& act) {
    for (auto& clb : _clb) clb->on_before_step(ctx, obs, act);
}

template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_after_step(const RunContext& ctx, const Obs& obs, const Act& act, const StepResult<Obs, Act, Info>& res) {
    for (auto& clb : _clb) clb->on_after_step(ctx, obs, act, res);
}


template<class Obs, class Act, class Info>
void OnCallbackList<Obs, Act, Info>::on_error(const RunContext& ctx, const Exception& exc) {
    for (auto& clb : _clb) clb->on_error(ctx, exc);
}

#endif