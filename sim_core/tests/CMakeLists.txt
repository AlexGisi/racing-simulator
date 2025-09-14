# include_directories(
#     ${CMAKE_CURRENT_SOURCE_DIR}/../include
# )
add_executable(sim_core_tests
    test_math.cpp
)

target_link_libraries(sim_core_tests PRIVATE
    racing_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(sim_core_tests
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DISCOVERY_TIMEOUT 30
)
