#pragma once

#include <cstddef>

#include <optpricer/optpricer.hpp>

double european_price(const optpricer::Market& market, double volatility, optpricer::OptionType type,
                      double strike, double maturity);

double geometric_asian_price(const optpricer::Market& market, double volatility, optpricer::OptionType type,
                             double strike, double maturity, std::size_t fixings);
