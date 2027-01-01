include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
    GIT_SHALLOW TRUE
)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

set(TEST_SOURCES
    utilities_test.cpp
    vector2_test.cpp
    vector2int_test.cpp
    vector3_test.cpp
    vector3int_test.cpp
    vector4_test.cpp
    quaternion_test.cpp
)

add_executable(agmath_tests ${TEST_SOURCES})
target_link_libraries(agmath_tests PRIVATE agmath GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(agmath_tests)