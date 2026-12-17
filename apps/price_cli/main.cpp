#include <chrono>
#include <exception>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

#include <optpricer/optpricer.hpp>

#include "closed_form.hpp"

using namespace optpricer;

using Settings = std::map<std::string, std::string>;

Settings default_settings() {
    return {
        {"model", "black_scholes"}, {"spot", "100"}, {"rate", "0.05"}, {"dividend_yield", "0"},
        {"volatility", "0.2"},
        {"v0", "0.04"}, {"kappa", "1.5"}, {"theta", "0.04"}, {"xi", "0.5"}, {"rho", "-0.7"},
        {"option", "european"}, {"type", "call"}, {"strike", "100"}, {"maturity", "1"},
        {"paths", "100000"}, {"steps", "100"}, {"seed", "42"}, {"threads", "0"},
    };
}

void read_settings(const std::string& path, Settings& settings) {
    std::ifstream file{path};
    if (!file) {
        throw std::runtime_error{"cannot open " + path};
    }
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream words{line.substr(0, line.find('#'))};
        std::string key, equals, value;
        if (!(words >> key)) {
            continue;
        }
        if (!(words >> equals >> value) || equals != "=") {
            throw std::runtime_error{"expected 'key = value': " + line};
        }
        if (!settings.contains(key)) {
            throw std::runtime_error{"unknown setting: " + key};
        }
        settings[key] = value;
    }
}

double number(const Settings& settings, const std::string& key) {
    std::istringstream text{settings.at(key)};
    double value = 0.0;
    if (!(text >> value) || !text.eof()) {
        throw std::runtime_error{key + " must be a number"};
    }
    return value;
}

std::size_t count(const Settings& settings, const std::string& key) {
    const double value = number(settings, key);
    if (value < 0.0 || value > 1e15) {
        throw std::runtime_error{key + " is out of range"};
    }
    return static_cast<std::size_t>(value);
}

template <class ModelType>
Expected<mc::Result> simulate(const Expected<ModelType>& model, const std::string& option, OptionType type,
                              double strike, double maturity, const mc::Config& config) {
    if (!model) {
        return std::unexpected{model.error()};
    }
    if (option == "european") {
        return mc::price(*model, instruments::EuropeanOption{type, strike, maturity}, config);
    }
    if (option == "asian_arithmetic") {
        return mc::price(*model, instruments::AsianOption{type, strike, maturity}, config);
    }
    if (option == "asian_geometric") {
        const instruments::AsianOption asian{type, strike, maturity, instruments::Averaging::geometric};
        return mc::price(*model, asian, config);
    }
    return make_error("unknown option: " + option);
}

void run(const Settings& settings, std::ostream& out) {
    const std::string model = settings.at("model");
    const std::string option = settings.at("option");
    const std::string type_name = settings.at("type");
    if (model != "black_scholes" && model != "heston") {
        throw std::runtime_error{"unknown model: " + model};
    }
    if (type_name != "call" && type_name != "put") {
        throw std::runtime_error{"type must be call or put"};
    }

    const OptionType type = type_name == "call" ? OptionType::call : OptionType::put;
    const double strike = number(settings, "strike");
    const double maturity = number(settings, "maturity");
    const double volatility = number(settings, "volatility");
    const Market market{number(settings, "spot"), number(settings, "rate"), number(settings, "dividend_yield")};
    const mc::Config config{count(settings, "paths"), count(settings, "steps"), count(settings, "seed"),
                            count(settings, "threads")};

    const auto start = std::chrono::steady_clock::now();
    Expected<mc::Result> result;
    if (model == "heston") {
        const models::HestonParams params{number(settings, "v0"), number(settings, "kappa"),
                                          number(settings, "theta"), number(settings, "xi"),
                                          number(settings, "rho")};
        result = simulate(models::Heston::create(market, params), option, type, strike, maturity, config);
    } else {
        result = simulate(models::BlackScholes::create(market, {volatility}), option, type, strike, maturity,
                          config);
    }
    const std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;

    if (!result) {
        throw std::runtime_error{result.error().message};
    }

    for (const auto& [key, value] : settings) {
        out << key << " = " << value << '\n';
    }
    const auto [low, high] = result->confidence_interval();
    out << "\nprice = " << result->price << '\n';
    out << "std_error = " << result->std_error << '\n';
    out << "ci95 = " << low << " .. " << high << '\n';
    out << "time_ms = " << elapsed.count() << '\n';

    if (model == "black_scholes" && option != "asian_arithmetic") {
        const double exact = option == "european"
            ? european_price(market, volatility, type, strike, maturity)
            : geometric_asian_price(market, volatility, type, strike, maturity, config.steps);
        out << "exact = " << exact << '\n';
        out << "difference_in_std_errors = " << (result->price - exact) / result->std_error << '\n';
    }
}

int main(int argc, char* argv[]) {
    if (argc > 3) {
        std::cerr << "usage: price_cli [setup-file] [output-file]\n";
        return 1;
    }
    try {
        Settings settings = default_settings();
        if (argc > 1) {
            read_settings(argv[1], settings);
        }
        if (argc > 2) {
            std::ofstream file{argv[2]};
            if (!file) {
                throw std::runtime_error{std::string{"cannot write "} + argv[2]};
            }
            run(settings, file);
        } else {
            run(settings, std::cout);
        }
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << '\n';
        return 1;
    }
}
