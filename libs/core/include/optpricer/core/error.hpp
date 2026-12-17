#pragma once

#include <expected>
#include <string>
#include <utility>

namespace optpricer {

struct Error {
    std::string message;
};

template <class T>
using Expected = std::expected<T, Error>;

[[nodiscard]] inline std::unexpected<Error> make_error(std::string message) {
    return std::unexpected<Error>{Error{std::move(message)}};
}

}
