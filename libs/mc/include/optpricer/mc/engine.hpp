#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>
#include <thread>
#include <vector>

#include "optpricer/core/concepts.hpp"
#include "optpricer/core/error.hpp"
#include "optpricer/core/types.hpp"
#include "optpricer/mc/config.hpp"
#include "optpricer/mc/statistics.hpp"
#include "optpricer/random/normal_source.hpp"

namespace optpricer::mc {

namespace detail {

template <Model M, Payoff P, NormalSource G>
[[nodiscard]] RunningStats run_worker(const M& model, const P& payoff, const Config& cfg, Real dt,
                                      std::uint64_t stream_id, std::size_t paths) {
    G generator{cfg.seed, stream_id};
    std::vector<Real> normals(cfg.steps * M::factor_count);
    std::vector<Real> path(cfg.steps);
    const std::span<const Real> z{normals};
    RunningStats stats;

    for (std::size_t i = 0; i < paths; ++i) {
        generator.fill(normals);
        auto state = model.initial_state();
        for (std::size_t step = 0; step < cfg.steps; ++step) {
            model.advance(state, dt, z.subspan(step * M::factor_count, M::factor_count));
            path[step] = model.spot(state);
        }
        stats.add(payoff(path));
    }
    return stats;
}

}

template <Model M, Payoff P, NormalSource G = random::Mt19937NormalSource>
[[nodiscard]] Expected<Result> price(const M& model, const P& payoff, const Config& cfg) {
    if (cfg.paths == 0) {
        return make_error("paths must be positive");
    }
    if (cfg.steps == 0) {
        return make_error("steps must be positive");
    }
    const Real maturity = payoff.maturity();
    if (!(maturity > 0.0)) {
        return make_error("maturity must be positive");
    }

    const std::size_t threads =
        cfg.threads != 0 ? cfg.threads : std::max(std::thread::hardware_concurrency(), 1u);
    const Real dt = maturity / static_cast<Real>(cfg.steps);

    std::vector<RunningStats> partial(threads);
    {
        std::vector<std::jthread> workers;
        for (std::size_t i = 0; i < threads; ++i) {
            const std::size_t begin = cfg.paths * i / threads;
            const std::size_t end = cfg.paths * (i + 1) / threads;
            workers.emplace_back([&, i, count = end - begin] {
                partial[i] = detail::run_worker<M, P, G>(model, payoff, cfg, dt, i, count);
            });
        }
    }

    RunningStats total;
    for (const RunningStats& stats : partial) {
        total.merge(stats);
    }

    const Real discount = std::exp(-model.market().rate * maturity);
    return Result{
        .price = discount * total.mean(),
        .std_error = discount * std::sqrt(total.variance() / static_cast<Real>(total.count())),
    };
}

}
