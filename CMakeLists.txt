cmake_minimum_required(VERSION 3.15)
project(lab05)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab05_demo
    src/demo/main.cpp
    src/memory/dynamic_memory_resource.cpp
)

target_include_directories(lab05_demo PRIVATE include)

find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

message(STATUS "Google Test found, building tests")

add_executable(lab05_tests
    tests/test_main.cpp
    tests/test_memory_resource.cpp
    tests/test_stack.cpp
    tests/test_compliance.cpp
    src/memory/dynamic_memory_resource.cpp
)

target_include_directories(lab05_tests PRIVATE include)
target_link_libraries(lab05_tests PRIVATE GTest::gtest GTest::gtest_main Threads::Threads)

enable_testing()
add_test(NAME lab05_tests COMMAND lab05_tests)