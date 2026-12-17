add_library(optpricer_mc INTERFACE)
add_library(optpricer::mc ALIAS optpricer_mc)

find_package(Threads REQUIRED)

target_include_directories(optpricer_mc INTERFACE include)

target_link_libraries(optpricer_mc INTERFACE
    optpricer::core
    optpricer::random
    optpricer::instruments
    optpricer::models
    Threads::Threads)
