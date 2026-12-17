#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <span>

#include "optpricer/core/concepts.hpp"
#include "optpricer/core/types.hpp"

namespace optpricer::instruments {

enum class Averaging : std::uint8_t { arithmetic, geometric };

class AsianOption {
public:
    constexpr AsianOption(OptionType type, Real strike, Real maturity,
                          Averaging averaging = Averaging::arithmetic) noexcept
        : type_{type}, strike_{strike}, maturity_{maturity}, averaging_{averaging} {}

    [[nodiscard]] constexpr OptionType type() const noexcept { return type_; }
    [[nodiscard]] constexpr Real strike() const noexcept { return strike_; }
    [[nodiscard]] constexpr Real maturity() const noexcept { return maturity_; }
    [[nodiscard]] constexpr Averaging averaging() const noexcept { return averaging_; }

    [[nodiscard]] Real operator()(std::span<const Real> path) const noexcept {
        const Real average = averaging_ == Averaging::arithmetic ? arithmetic_mean(path)
                                                                 : geometric_mean(path);
        return type_ == OptionType::call ? std::max(average - strike_, 0.0)
                                         : std::max(strike_ - average, 0.0);
    }

private:
    [[nodiscard]] static Real arithmetic_mean(std::span<const Real> path) noexcept {
        const Real sum = std::ranges::fold_left(path, 0.0, std::plus{});
        return sum / static_cast<Real>(path.size());
    }

    [[nodiscard]] static Real geometric_mean(std::span<const Real> path) noexcept {
        const Real log_sum = std::ranges::fold_left(
            path, 0.0, [](Real acc, Real spot) { return acc + std::log(spot); });
        return std::exp(log_sum / static_cast<Real>(path.size()));
    }

    OptionType type_;
    Real strike_;
    Real maturity_;
    Averaging averaging_;
};

static_assert(Payoff<AsianOption>);

}
