add_library(optpricer_models INTERFACE)
add_library(optpricer::models ALIAS optpricer_models)

target_include_directories(optpricer_models INTERFACE include)
target_link_libraries(optpricer_models INTERFACE optpricer::core)
