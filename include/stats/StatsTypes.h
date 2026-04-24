#ifndef STATSTYPES_H
#define STATSTYPES_H

#include <cstddef>
#include <cmath>
#include <concepts>
#include <random>
#include <algorithm>
#include <unordered_map>
#include <cassert>
#include <format>

template<typename T>
concept Arithmetic = std::integral<T> || std::floating_point<T>;

template<Arithmetic T>
struct IOnlineStats {
    virtual ~IOnlineStats() = default;
    virtual void add(const T& x) = 0;
    virtual std::string name() const = 0;
    virtual std::string summary() const = 0;
};


template<std::floating_point T>
struct ABC final : public IOnlineStats<T> {
    std::size_t upper_point = 5000;
    std::size_t smaller = 0;

    void add(const T& x) override;
    std::string name() const override;
    std::string summary() const override;
};

template<std::floating_point T>
void ABC<T>::add(const T& x) {
    if (x < upper_point) ++smaller;
}

template<std::floating_point T>
std::string ABC<T>::name() const {
    return "ABC";
}

template<std::floating_point T>
std::string ABC<T>::summary() const {
    return std::format("smaller_than_{}={}", upper_point, smaller);
}


template<std::floating_point T>
struct OnlineMeanVar final : public IOnlineStats<T> {
    std::size_t count = 0;
    T mean = T(0.0);
    T m2 = T(0.0);

    void add(const T& x) override;
    std::string name() const override;
    std::string summary() const override;

    T variance() const;
    T stddev() const;
};

template<std::floating_point T>
void OnlineMeanVar<T>::add(const T& x) {
    count++;
    T delta = x - mean;
    mean += delta / static_cast<T>(count);
    T delta2 = x - mean;
    m2 += delta * delta2;
}

template<std::floating_point T>
T OnlineMeanVar<T>::variance() const {
    return (count >= 2) ? (m2 / static_cast<T>(count - 1)) : 0.0;
}

template<std::floating_point T>
T OnlineMeanVar<T>::stddev() const {
    return std::sqrt(variance());
}

template<std::floating_point T>
std::string OnlineMeanVar<T>::name() const {
    return "mean_var";
}

template<std::floating_point T>
std::string OnlineMeanVar<T>::summary() const {
    return std::format("mean={:.4f} std={:.4f} n={}", mean, stddev(), count);
}



template<Arithmetic T>
struct OnlineMinMax final : public IOnlineStats<T> {
    bool has = false;
    T min{};
    T max{};

    void add(const T& x) override;
    std::string name() const override;
    std::string summary() const override;
};

template<Arithmetic T>
void OnlineMinMax<T>::add(const T& x) {
    if (!has) {
        has = true;
        min = max = x;
        return;
    }

    if (x < min) min = x;
    if (x > max) max = x;
}

template<Arithmetic T>
std::string OnlineMinMax<T>::name() const {
    return "min_max";
}

template<Arithmetic T>
std::string OnlineMinMax<T>::summary() const {
    return std::format("min={:.4f} max={:.4f}", min, max);
}



template<std::floating_point T>
struct EMA final : public IOnlineStats<T> {
    bool has = false;
    T alpha = T(0.1);
    T value = T(0.0);

    EMA(T a = T(0.1));

    void add(const T& x) override;
    std::string name() const override;
    std::string summary() const override;
};

template<std::floating_point T>
EMA<T>::EMA(T a) : alpha(a) {
    assert(a > T(0) && a <= T(1));
}

template<std::floating_point T>
void EMA<T>::add(const T& x) {
    if (!has) {
        has = true;
        value = x;
        return;
    }

    value = alpha * x + (1.0 - alpha) * value;
}

template<std::floating_point T>
std::string EMA<T>::name() const {
    return "ema";
}

template<std::floating_point T>
std::string EMA<T>::summary() const {
    return std::format("ema={:.4f}", value);
}



template<std::floating_point T>
struct BasicQuantiles {
    T p50 = std::numeric_limits<T>::quiet_NaN();
    T p90 = std::numeric_limits<T>::quiet_NaN();
    T p99 = std::numeric_limits<T>::quiet_NaN();
};

template<std::floating_point T, class PRNG = std::mt19937_64>
class ReservoirSampler final : public IOnlineStats<T> {
    private:
    std::size_t _maxn = 0;
    std::size_t _seen = 0;
    std::vector<T> _buf;
    PRNG _rng;

    public:
    ReservoirSampler(std::size_t k = 1024, std::size_t seed = 0);
    void add(const T& x) override;
    std::string name() const override;
    std::string summary() const override;

    void reset(std::size_t seed = 0);

    T quantile(double p) const;
    BasicQuantiles<T> quantile_basic() const;

    T median() const;
    T moda() const;

    inline std::size_t capacity() const { return _maxn; }
    inline std::size_t seen() const { return _seen; }
    inline std::size_t size() const { return _buf.size(); }

    inline const std::vector<T>& data() const { return _buf; }
};

template<std::floating_point T, class PRNG>
ReservoirSampler<T, PRNG>::ReservoirSampler(std::size_t k, std::size_t seed) : _maxn(k), _rng(seed) {
    _buf.reserve(_maxn);
}

template<std::floating_point T, class PRNG>
void ReservoirSampler<T, PRNG>::reset(std::size_t seed) {
    _seen = 0;
    _buf.clear();
    _rng.seed(seed);
}

template<std::floating_point T, class PRNG>
void ReservoirSampler<T, PRNG>::add(const T& x) {
    ++_seen;

    if (_buf.size() < _maxn) {
        _buf.push_back(x);
    }

    else {
        std::uniform_int_distribution<std::size_t> dist(0, _seen - 1);
        std::size_t j = dist(_rng);
        if (j < _maxn) _buf[j] = x;
    }
}

template<std::floating_point T, class PRNG>
std::string ReservoirSampler<T, PRNG>::name() const {
    return "reservoir";
}

template<std::floating_point T, class PRNG>
std::string ReservoirSampler<T, PRNG>::summary() const {
    return std::format("median={:.4f}, moda={:.4f}, quantiles=[p50={}, p90={}, p99={}]", median(), moda(), quantile_basic().p50, quantile_basic().p90, quantile_basic().p99);
}

template<std::floating_point T, class PRNG>
T ReservoirSampler<T, PRNG>::quantile(double p) const {
    std::vector<T> _buf_cp(_buf);
    if (_buf_cp.empty()) return std::numeric_limits<double>::quiet_NaN();
    if (p <= 0.0) p = 0.0;
    if (p >= 1.0) p = 1.0;

    std::sort(_buf_cp.begin(), _buf_cp.end());
    if (_buf_cp.size() == 1) return _buf_cp[0];

    const double pos = p * (_buf_cp.size() - 1);
    const std::size_t i = static_cast<std::size_t>(std::floor(pos));
    const std::size_t j = static_cast<std::size_t>(std::ceil(pos));
    const double frac = pos - static_cast<double>(i);

    const T a = _buf_cp[i];
    const T b = _buf_cp[j];
    return a + frac * (b - a);
}

template<std::floating_point T, class PRNG>
BasicQuantiles<T> ReservoirSampler<T, PRNG>::quantile_basic() const {
    BasicQuantiles<T> q;
    q.p50 = quantile(0.50);
    q.p90 = quantile(0.90);
    q.p99 = quantile(0.99);
    return q;
}

template<std::floating_point T, class PRNG>
T ReservoirSampler<T, PRNG>::median() const {
    std::vector<T> _buf_cp(_buf);
    size_t n = _buf_cp.size();
    if (n == 0) return std::numeric_limits<T>::quiet_NaN();
    size_t mid = n / 2;

    std::nth_element(_buf_cp.begin(), _buf_cp.begin() + mid, _buf_cp.end());

    if (n % 2 == 1) return _buf_cp[mid];

    T m1 = _buf_cp[mid];
    std::nth_element(_buf_cp.begin(), _buf_cp.begin() + mid - 1, _buf_cp.end());
    return 0.5 * (m1 + _buf_cp[mid - 1]);
}

template<std::floating_point T, class PRNG>
T ReservoirSampler<T, PRNG>::moda() const {
    std::unordered_map<T, size_t> freq;

    for (const T& x : _buf) freq[x]++;
    return std::max_element(freq.begin(), freq.end(), [](auto& a, auto& b){ return a.second < b.second; })->first;
}



struct EpisodeRecord {
    std::size_t episode_idx = 0;
    std::size_t steps = 0;
    double return_sum = 0.0;

    bool terminated = false;
    bool truncated = false;
    bool forced_truncation = false;

    double max_drawdown = 0.0;
    double volatility = 0.0;
};

struct EvalReport {
    std::size_t episodes = 0;
    
    std::size_t terminated_count = 0;
    std::size_t truncated_count = 0;
    std::size_t forced_trunc_count = 0;
};


#endif