#pragma once

#include <algorithm>
#include <span>

#include "optpricer/core/concepts.hpp"
#include "optpricer/core/types.hpp"

namespace optpricer::instruments {

class EuropeanOption {
public:
    constexpr EuropeanOption(OptionType type, Real strike, Real maturity) noexcept
        : type_{type}, strike_{strike}, maturity_{maturity} {}

    [[nodiscard]] constexpr OptionType type() const noexcept { return type_; }
    [[nodiscard]] constexpr Real strike() const noexcept { return strike_; }
    [[nodiscard]] constexpr Real maturity() const noexcept { return maturity_; }

    [[nodiscard]] Real operator()(std::span<const Real> path) const noexcept {
        const Real final_spot = path.back();
        return type_ == OptionType::call ? std::max(final_spot - strike_, 0.0)
                                         : std::max(strike_ - final_spot, 0.0);
    }

private:
    OptionType type_;
    Real strike_;
    Real maturity_;
};

static_assert(Payoff<EuropeanOption>);

}
