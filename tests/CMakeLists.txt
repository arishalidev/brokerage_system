include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.18.0
)

FetchContent_MakeAvailable(googletest)

add_executable(unit_tests BrokerageSystemTests.cpp AccountTests.cpp OrderTests.cpp)
target_link_libraries(unit_tests PRIVATE BrokerageSystem GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(unit_tests)
