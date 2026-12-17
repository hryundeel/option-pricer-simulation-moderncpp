#include "closed_form.hpp"

#include <cmath>

using namespace optpricer;

namespace {

double normal_cdf(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double black_formula(OptionType type, double forward, double strike, double stdev, double discount) {
    const double d1 = std::log(forward / strike) / stdev + 0.5 * stdev;
    const double d2 = d1 - stdev;
    if (type == OptionType::call) {
        return discount * (forward * normal_cdf(d1) - strike * normal_cdf(d2));
    }
    return discount * (strike * normal_cdf(-d2) - forward * normal_cdf(-d1));
}

}

double european_price(const Market& market, double volatility, OptionType type, double strike, double maturity) {
    const double forward = market.spot * std::exp((market.rate - market.dividend_yield) * maturity);
    const double discount = std::exp(-market.rate * maturity);
    return black_formula(type, forward, strike, volatility * std::sqrt(maturity), discount);
}

double geometric_asian_price(const Market& market, double volatility, OptionType type, double strike,
                             double maturity, std::size_t fixings) {
    const double n = static_cast<double>(fixings);
    const double drift = market.rate - market.dividend_yield - 0.5 * volatility * volatility;
    const double mean = std::log(market.spot) + drift * maturity * (n + 1) / (2 * n);
    const double variance = volatility * volatility * maturity * (n + 1) * (2 * n + 1) / (6 * n * n);
    const double discount = std::exp(-market.rate * maturity);
    return black_formula(type, std::exp(mean + 0.5 * variance), strike, std::sqrt(variance), discount);
}
