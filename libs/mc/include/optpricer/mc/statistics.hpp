#pragma once

#include <cstddef>

#include "optpricer/core/types.hpp"

namespace optpricer::mc {

class RunningStats {
public:
    void add(Real x) noexcept {
        ++n_;
        const Real delta = x - mean_;
        mean_ += delta / static_cast<Real>(n_);
        m2_ += delta * (x - mean_);
    }

    RunningStats& merge(const RunningStats& other) noexcept {
        if (other.n_ == 0) {
            return *this;
        }
        if (n_ == 0) {
            *this = other;
            return *this;
        }
        const Real na = static_cast<Real>(n_);
        const Real nb = static_cast<Real>(other.n_);
        const Real n = na + nb;
        const Real delta = other.mean_ - mean_;
        mean_ += delta * nb / n;
        m2_ += other.m2_ + delta * delta * na * nb / n;
        n_ += other.n_;
        return *this;
    }

    [[nodiscard]] std::size_t count() const noexcept { return n_; }
    [[nodiscard]] Real mean() const noexcept { return mean_; }

    [[nodiscard]] Real variance() const noexcept {
        if (n_ < 2) {
            return 0.0;
        }
        return m2_ / static_cast<Real>(n_ - 1);
    }

private:
    std::size_t n_ = 0;
    Real mean_ = 0.0;
    Real m2_ = 0.0;
};

}
