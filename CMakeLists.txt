cmake_minimum_required(VERSION 3.14)
project(shelfsense LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Show more compiler warnings so mistakes are caught early.
add_compile_options(-Wall -Wextra -Wpedantic)

# Download GoogleTest (the testing library) as part of the build.
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(money_test tests/money_test.cpp)
target_include_directories(money_test PRIVATE src)
target_link_libraries(money_test PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(money_test)
