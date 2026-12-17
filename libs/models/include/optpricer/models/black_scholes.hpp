#pragma once

#include <cmath>
#include <cstddef>
#include <span>

#include "optpricer/core/concepts.hpp"
#include "optpricer/core/error.hpp"
#include "optpricer/core/types.hpp"

namespace optpricer::models {

struct BlackScholesParams {
    Real volatility;
};

class BlackScholes {
public:
    struct State {
        Real log_spot;
    };
    static constexpr std::size_t factor_count = 1;

    [[nodiscard]] static Expected<BlackScholes> create(const Market& market,
                                                       const BlackScholesParams& params) {
        if (!(market.spot > 0.0)) {
            return make_error("spot must be positive");
        }
        if (!(params.volatility > 0.0)) {
            return make_error("volatility must be positive");
        }
        return BlackScholes{market, params};
    }

    [[nodiscard]] const Market& market() const noexcept { return market_; }
    [[nodiscard]] Real volatility() const noexcept { return params_.volatility; }

    [[nodiscard]] State initial_state() const noexcept { return {std::log(market_.spot)}; }

    void advance(State& s, Real dt, std::span<const Real> z) const noexcept {
        const Real sigma = params_.volatility;
        const Real drift = market_.rate - market_.dividend_yield - 0.5 * sigma * sigma;
        s.log_spot += drift * dt + sigma * std::sqrt(dt) * z[0];
    }

    [[nodiscard]] Real spot(const State& s) const noexcept { return std::exp(s.log_spot); }

private:
    BlackScholes(const Market& market, const BlackScholesParams& params) noexcept
        : market_{market}, params_{params} {}

    Market market_;
    BlackScholesParams params_;
};

static_assert(Model<BlackScholes>);

}
