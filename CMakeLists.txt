cmake_minimum_required(VERSION 3.25)

project(optpricer
    VERSION 0.1.0
    DESCRIPTION "C++23 Monte Carlo option pricer (Black-Scholes, Heston)"
    LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(optpricer_warnings INTERFACE)
if(MSVC)
    target_compile_options(optpricer_warnings INTERFACE /W4)
else()
    target_compile_options(optpricer_warnings INTERFACE
        -Wall -Wextra -Wpedantic
        -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast)
endif()

add_subdirectory(libs/core)
add_subdirectory(libs/random)
add_subdirectory(libs/instruments)
add_subdirectory(libs/models)
add_subdirectory(libs/mc)
add_subdirectory(libs/optpricer)

if(PROJECT_IS_TOP_LEVEL)
    add_subdirectory(apps/price_cli)
endif()
