#pragma once

#include <cstdint>
#include <random>
#include <span>

#include "optpricer/core/concepts.hpp"
#include "optpricer/core/types.hpp"

namespace optpricer::random {

class Mt19937NormalSource {
public:
    Mt19937NormalSource(std::uint64_t seed, std::uint64_t stream_id)
        : engine_{make_engine(seed, stream_id)} {}

    void fill(std::span<Real> out) noexcept {
        for (Real& z : out) {
            z = normal_(engine_);
        }
    }

private:
    static std::mt19937_64 make_engine(std::uint64_t seed, std::uint64_t stream_id) {
        std::seed_seq seq{
            static_cast<std::uint32_t>(seed),
            static_cast<std::uint32_t>(seed >> 32),
            static_cast<std::uint32_t>(stream_id),
            static_cast<std::uint32_t>(stream_id >> 32),
        };
        return std::mt19937_64{seq};
    }

    std::mt19937_64 engine_;
    std::normal_distribution<Real> normal_{0.0, 1.0};
};

static_assert(NormalSource<Mt19937NormalSource>);

}
