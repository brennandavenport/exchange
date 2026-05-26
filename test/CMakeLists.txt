add_executable(run_tests
        test_orderbook.cpp
        ${CMAKE_SOURCE_DIR}/src/orderbook.cpp
)

target_link_libraries(run_tests
        gtest_main
        gmock_main
)

target_include_directories(run_tests
        PRIVATE ${CMAKE_SOURCE_DIR}/include
)

include(GoogleTest)
gtest_discover_tests(run_tests)