add_library(optpricer_random INTERFACE)
add_library(optpricer::random ALIAS optpricer_random)

target_include_directories(optpricer_random INTERFACE include)
target_link_libraries(optpricer_random INTERFACE optpricer::core)
