#pragma once

#include <cstdint>

namespace optpricer {

using Real = double;

enum class OptionType : std::uint8_t { call, put };

struct Market {
    Real spot;
    Real rate;
    Real dividend_yield = 0.0;
};

}
