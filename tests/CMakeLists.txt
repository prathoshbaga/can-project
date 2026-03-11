cmake_minimum_required(VERSION 3.14)

# GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)

# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Enable testing
enable_testing()

# Test executable
add_executable(can_tests
    InterfaceUnitTest.cpp
)

target_link_libraries(can_tests
    PRIVATE
    can_interface
    gtest_main
)

# Discover tests
include(GoogleTest)
gtest_discover_tests(can_tests)