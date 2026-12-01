cmake_minimum_required(VERSION 3.20...3.24)

project(lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(observations
    src/observation.cpp
    src/criterion.cpp
    src/observation_array.cpp
    src/observation_tree.cpp
)

target_include_directories(observations PUBLIC include)

add_executable(lab5 src/main.cpp)
target_link_libraries(lab5 PRIVATE observations)

find_package(GTest QUIET)
if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
    )
    FetchContent_MakeAvailable(googletest)
endif()

enable_testing()
add_executable(lab5_tests tests/test_observations.cpp)
target_link_libraries(lab5_tests PRIVATE observations GTest::gtest_main)

option(ENABLE_ASAN "Enable AddressSanitizer" OFF)

foreach(target observations lab5 lab5_tests)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if(ENABLE_ASAN)
        target_compile_options(${target} PRIVATE -fsanitize=address -fno-omit-frame-pointer -g)
        target_link_options(${target} PRIVATE -fsanitize=address)
    endif()
endforeach()

include(GoogleTest)
gtest_discover_tests(lab5_tests)
