#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <span>

#include "optpricer/core/concepts.hpp"
#include "optpricer/core/error.hpp"
#include "optpricer/core/types.hpp"

namespace optpricer::models {

struct HestonParams {
    Real v0;
    Real kappa;
    Real theta;
    Real xi;
    Real rho;
};

class Heston {
public:
    struct State {
        Real log_spot;
        Real variance;
    };
    static constexpr std::size_t factor_count = 2;

    [[nodiscard]] static Expected<Heston> create(const Market& market, const HestonParams& params) {
        if (!(market.spot > 0.0)) {
            return make_error("spot must be positive");
        }
        if (!(params.v0 > 0.0) || !(params.kappa > 0.0) || !(params.theta > 0.0) || !(params.xi > 0.0)) {
            return make_error("v0, kappa, theta and xi must be positive");
        }
        if (!(params.rho > -1.0 && params.rho < 1.0)) {
            return make_error("rho must be in (-1, 1)");
        }
        return Heston{market, params};
    }

    [[nodiscard]] const Market& market() const noexcept { return market_; }

    [[nodiscard]] State initial_state() const noexcept {
        return {std::log(market_.spot), params_.v0};
    }

    void advance(State& s, Real dt, std::span<const Real> z) const noexcept {
        const auto [v0, kappa, theta, xi, rho] = params_;
        const Real v = std::max(s.variance, 0.0);
        const Real sqrt_v_dt = std::sqrt(v * dt);
        const Real z_spot = z[0];
        const Real z_var = rho * z[0] + std::sqrt(1.0 - rho * rho) * z[1];

        s.log_spot += (market_.rate - market_.dividend_yield - 0.5 * v) * dt + sqrt_v_dt * z_spot;
        s.variance += kappa * (theta - v) * dt + xi * sqrt_v_dt * z_var;
    }

    [[nodiscard]] Real spot(const State& s) const noexcept { return std::exp(s.log_spot); }

private:
    Heston(const Market& market, const HestonParams& params) noexcept
        : market_{market}, params_{params} {}

    Market market_;
    HestonParams params_;
};

static_assert(Model<Heston>);

}
