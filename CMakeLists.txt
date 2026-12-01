cmake_minimum_required(VERSION 3.16)
project(PR_coverage_Test CXX)

set(CMAKE_CXX_STANDARD 17)

# ---------------------------------------------------------------------------
# Coverage flags – enabled when building for test/CI.
# Pass -DENABLE_COVERAGE=ON to turn on gcov instrumentation.
# ---------------------------------------------------------------------------
option(ENABLE_COVERAGE "Enable gcov coverage instrumentation" OFF)

if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

# ---------------------------------------------------------------------------
# Library under test
# ---------------------------------------------------------------------------
add_library(calculator STATIC
    src/calculator.cpp
    src/calculator_operations.cpp
)
target_include_directories(calculator PUBLIC include)

# ---------------------------------------------------------------------------
# Tests
# ---------------------------------------------------------------------------
enable_testing()

add_executable(test_l1 tests/l1/test_l1.cpp)
target_link_libraries(test_l1 PRIVATE calculator)
add_test(NAME L1Tests COMMAND test_l1)

