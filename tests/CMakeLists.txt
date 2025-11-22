find_package(GTest REQUIRED)

add_executable(ct_fsm_tests
    test_test.cpp
    meta_test.cpp
)

target_link_libraries(ct_fsm_tests
    PRIVATE
        ct_fsm  
        GTest::gtest
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(ct_fsm_tests)
