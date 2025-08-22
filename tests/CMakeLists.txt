add_executable(test_bs tests_bs.cpp)
target_link_libraries(test_bs PRIVATE options_interface pricing)
enable_default_warnings(test_bs)
add_test(NAME test_bs COMMAND test_bs)

add_executable(test_mc tests_mc.cpp)
target_link_libraries(test_mc PRIVATE options_interface pricing)
enable_default_warnings(test_mc)
add_test(NAME test_mc COMMAND test_mc)

add_executable(test_rng tests_rng.cpp)
target_link_libraries(test_rng PRIVATE options_interface core)
enable_default_warnings(test_rng)
add_test(NAME test_rng COMMAND test_rng)

add_executable(test_binomial tests_binomial.cpp)
target_link_libraries(test_binomial PRIVATE options_interface pricing)
enable_default_warnings(test_binomial)
add_test(NAME test_binomial COMMAND test_binomial)


