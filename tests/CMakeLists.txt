find_package(GTest CONFIG REQUIRED)

add_executable(hs_tests
    test_timeline.cpp
    test_rule_parser.cpp
    test_keyframe.cpp
)
target_link_libraries(hs_tests PRIVATE
    GTest::gtest GTest::gtest_main
    hs_timeline hs_automation hs_media
)

include(GoogleTest)
gtest_discover_tests(hs_tests)
