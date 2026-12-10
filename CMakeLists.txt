cmake_minimum_required(VERSION 3.14)
project(shelfsense LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Show more compiler warnings so mistakes are caught early.
add_compile_options(-Wall -Wextra -Wpedantic)

# The engine code, built as a library that tests (and later the server) can use.
add_library(shelfsense_core
  src/crc32.cpp
  src/codec.cpp
)
target_include_directories(shelfsense_core PUBLIC src)

# Download GoogleTest (the testing library) as part of the build.
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(shelfsense_tests
  tests/money_test.cpp
  tests/crc32_test.cpp
  tests/codec_test.cpp
)
target_link_libraries(shelfsense_tests PRIVATE shelfsense_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(shelfsense_tests)
