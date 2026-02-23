cmake_minimum_required(VERSION 3.14)
project(OctalCalculator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

option(BUILD_TESTS "Build unit tests" ON)

add_library(Octal STATIC src/Octal.cpp)

target_include_directories(Octal PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/include 
)

add_executable(OctalCalculatorApp src/main.cpp)
target_link_libraries(OctalCalculatorApp Octal)

if(BUILD_TESTS)
    add_executable(runTests tests/OctalTests.cpp)
    target_link_libraries(runTests Octal ${GTEST_LIBRARIES})
    enable_testing()
    add_test(NAME OctalTests COMMAND runTests)
endif()