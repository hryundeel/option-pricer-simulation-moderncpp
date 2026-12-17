add_library(optpricer_core INTERFACE)
add_library(optpricer::core ALIAS optpricer_core)

target_include_directories(optpricer_core INTERFACE include)

target_compile_features(optpricer_core INTERFACE cxx_std_23)
