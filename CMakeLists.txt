cmake_minimum_required(VERSION 3.14)
project(StackProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_executable(stack_demo
    src/main.cpp
    src/FixedBlockMemoryResource.cpp
)

target_include_directories(stack_demo PRIVATE include)


include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(stack_tests
    tests/test_stack.cpp
    src/FixedBlockMemoryResource.cpp
)

target_include_directories(stack_tests PRIVATE include)
target_link_libraries(stack_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(stack_tests)