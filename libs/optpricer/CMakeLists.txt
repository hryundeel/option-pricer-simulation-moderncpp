add_library(optpricer_optpricer INTERFACE)
add_library(optpricer::optpricer ALIAS optpricer_optpricer)

target_include_directories(optpricer_optpricer INTERFACE include)
target_link_libraries(optpricer_optpricer INTERFACE
    optpricer::core
    optpricer::random
    optpricer::instruments
    optpricer::models
    optpricer::mc)
