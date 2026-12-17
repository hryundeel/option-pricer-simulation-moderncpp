add_executable(price_cli main.cpp closed_form.cpp)
target_link_libraries(price_cli PRIVATE optpricer::optpricer optpricer_warnings)
