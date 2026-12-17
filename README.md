# optpricer

C++23 library for pricing European and Asian options under the Black-Scholes and Heston models with a multithreaded Monte Carlo engine.

## Build

Requires CMake 3.25+ and a C++23 compiler.

```bash
cmake --preset release
cmake --build --preset release
```

The `debug` preset builds without optimisation and treats warnings as errors.

## Command line

```bash
./build/release/apps/price_cli/price_cli [setup-file] [output-file]
```

The setup file contains `key = value` lines, `#` starts a comment. Missing keys use defaults, see [`apps/price_cli/setup.txt`](apps/price_cli/setup.txt) for all keys. The output is written to `output-file`, or to the terminal if it is omitted. It contains the setup used, the price, standard error, 95% confidence interval and run time. For Black-Scholes with a `european` or `asian_geometric` option it also contains the closed-form price and the difference in standard errors.

## Library usage

```cpp
#include <optpricer/optpricer.hpp>
using namespace optpricer;

Market market{.spot = 100.0, .rate = 0.05};
instruments::EuropeanOption call{OptionType::call, 100.0, 1.0};

auto model  = models::Heston::create(market, {.v0 = 0.04, .kappa = 2.0, .theta = 0.04, .xi = 0.3, .rho = -0.7});
auto result = mc::price(*model, call, {.paths = 1'000'000, .steps = 252});
if (result) {
    std::println("{:.4f} +/- {:.4f}", result->price, result->std_error);
} else {
    std::println("error: {}", result.error().message);
}
```

For Asian options the time steps are the fixing dates:

```cpp
instruments::AsianOption asian{OptionType::call, 100.0, 1.0, instruments::Averaging::arithmetic};
auto bs     = models::BlackScholes::create(market, {.volatility = 0.2});
auto result = bs.and_then([&](const auto& m) { return mc::price(m, asian, {.steps = 12}); });
```

## Using it in your own project

```cmake
include(FetchContent)
FetchContent_Declare(optpricer
    GIT_REPOSITORY https://github.com/hryundeel/option-pricer-simulation-moderncpp.git
    GIT_TAG        main)
FetchContent_MakeAvailable(optpricer)

target_link_libraries(my_app PRIVATE optpricer::optpricer)
```

`add_subdirectory(path/to/option-pricer-simulation-moderncpp)` works as well.
