#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>

#include "optpricer/core/types.hpp"

namespace optpricer::mc {

struct Config {
    std::size_t paths = 100'000;
    std::size_t steps = 100;
    std::uint64_t seed = 42;
    std::size_t threads = 0;
};

struct Result {
    Real price;
    Real std_error;

    [[nodiscard]] constexpr std::pair<Real, Real> confidence_interval(Real z = 1.96) const noexcept {
        return {price - z * std_error, price + z * std_error};
    }
};

}
