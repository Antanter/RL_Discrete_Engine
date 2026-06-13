# RL_Discrete_Engine

A C++ framework for running and evaluating reinforcement learning agents in discrete environments. Designed around a Gymnasium-compatible interface, with a focus on clean separation between environment, agent, runner, and statistics collection.

## Architecture

The core abstractions are fully parameterized via C++ templates:

- `IEnvironment<Obs, Act, Info>` — implement `reset()` and `step()` to define any discrete environment
- `IAgent<Obs, Act, Info>` — implement `act()` and optionally `observe()` for online learning
- `ICallback<Obs, Act, Info>` — event hooks at each stage of a run (episode begin/end, before/after act, before/after step)
- `Runner<Obs, Act, Info>` — executes episodes and dispatches events to registered callbacks

Statistics are computed online without storing episode history: Welford's algorithm for mean/variance, Reservoir Sampling for quantiles, EMA, and MinMax.

## Build

Requires CMake and a C++20-compatible compiler.

```bash
make build
```

By default builds in `Debug` mode. For release:

```bash
BUILD_TYPE=Release make build
```

## Usage

```bash
./build/environ [options]
```

### Example runs

```bash
# Random agent, 10 episodes
./build/environ --agent random --episodes 10

# Market agent with CSV logging
./build/environ --agent market --logger csv --log-path logs/market_eval.csv

# Market agent with CLI output and statistics
./build/environ --agent market --logger cli --stats reservoir,mean_var --episodes 20
```

### Key options

| Flag | Default | Description |
|---|---|---|
| `--csv PATH` | `data/test_matches.csv` | Match data to load |
| `--agent random\|market` | `random` | Agent to use |
| `--episodes N` | `5` | Number of episodes |
| `--seed N` | `42` | Random seed |
| `--initial-bankroll X` | `100` | Starting bankroll |
| `--end-on-bankruptcy` | `true` | Terminate episode on bankroll ≤ 0 |
| `--logger csv\|cli` | none | Enable logging |
| `--stats mean_var\|minmax\|ema\|reservoir` | none | Online statistics to track |

Run `--help` for the full list.

## Example output

```
ep=10, steps=124, return=87.4
ep=20, steps=231, return=102.1

Statistics:

[reservoir] median=0.0000, moda=0.0000, quantiles=[p50=0, p90=118.8, p99=223.6]
[mean_var]  mean=8.1642 std=111.1657 n=15
```

## Included example

`SportsBettingEnvironment` — a discrete environment backed by real match data (CSV). The agent observes match odds and bankroll, then decides whether to bet on home/away/draw or pass, and how much to stake.

Two agents are provided as baselines: `RandomAgent` and `MarketAgent` (odds-based heuristic with configurable stake sizing and loss streak penalty).
