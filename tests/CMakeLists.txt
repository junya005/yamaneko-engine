find_package(GTest CONFIG REQUIRED)

file(GLOB_RECURSE TEST_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
)

add_executable(yamaneko_tests ${TEST_SOURCES})

target_link_libraries(yamaneko_tests PRIVATE
    yamaneko_core
    GTest::gtest
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(yamaneko_tests)
