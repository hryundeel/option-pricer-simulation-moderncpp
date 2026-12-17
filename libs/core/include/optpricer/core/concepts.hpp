#pragma once

#include <concepts>
#include <cstddef>
#include <cstdint>
#include <span>
#include <utility>

#include "optpricer/core/types.hpp"

namespace optpricer {

template <class M>
concept Model = requires(const M& m, typename M::State& s, Real dt, std::span<const Real> z) {
    typename M::State;
    requires std::copyable<typename M::State>;
    { M::factor_count } -> std::convertible_to<std::size_t>;
    { m.market() } -> std::convertible_to<const Market&>;
    { m.initial_state() } -> std::same_as<typename M::State>;
    { m.advance(s, dt, z) } noexcept -> std::same_as<void>;
    { m.spot(std::as_const(s)) } noexcept -> std::convertible_to<Real>;
};

template <class P>
concept Payoff = requires(const P& p, std::span<const Real> path) {
    { p.maturity() } -> std::convertible_to<Real>;
    { p(path) } noexcept -> std::convertible_to<Real>;
};

template <class G>
concept NormalSource =
    std::constructible_from<G, std::uint64_t, std::uint64_t> &&
    requires(G& g, std::span<Real> out) {
        { g.fill(out) } noexcept -> std::same_as<void>;
    };

}
