cmake_minimum_required(VERSION 3.16)
project(trinity_travels CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ----------------------------------------------------------------------------
# Core library used by both the CLI demo and the cucumber-cpp test runner.
# ----------------------------------------------------------------------------
add_library(trinity_core
    src/seat_recommender.cpp
    src/booking_system.cpp
)
target_include_directories(trinity_core PUBLIC src)

# ----------------------------------------------------------------------------
# Standalone demo executable (no Cucumber dependency).
# ----------------------------------------------------------------------------
add_executable(trinity_demo src/main.cpp)
target_link_libraries(trinity_demo PRIVATE trinity_core)

# ----------------------------------------------------------------------------
# Optional: cucumber-cpp BDD test runner.
#
# Build with:
#     cmake -S . -B build -DTRINITY_BUILD_BDD=ON
#     cmake --build build
#
# Requires:
#     - Boost 1.66+ (test, regex, thread, system, program_options, filesystem)
#     - cucumber-cpp installed and discoverable as cucumber-cpp::cucumber-cpp
#       (https://github.com/cucumber/cucumber-cpp)
# ----------------------------------------------------------------------------
option(TRINITY_BUILD_BDD "Build cucumber-cpp step definitions" OFF)

if (TRINITY_BUILD_BDD)
    find_package(Boost 1.66 REQUIRED COMPONENTS
        unit_test_framework regex thread system program_options filesystem)
    find_package(cucumber-cpp REQUIRED)

    add_executable(trinity_steps
        step_definitions/auth_steps.cpp
        step_definitions/booking_steps.cpp
        step_definitions/recommendation_steps.cpp
    )
    target_include_directories(trinity_steps PRIVATE step_definitions)
    target_link_libraries(trinity_steps PRIVATE
        trinity_core
        cucumber-cpp::cucumber-cpp
        Boost::unit_test_framework
        Boost::regex
        Boost::thread
        Boost::system
        Boost::program_options
        Boost::filesystem
    )
    target_compile_definitions(trinity_steps PRIVATE BOOST_TEST_DYN_LINK)
endif()
