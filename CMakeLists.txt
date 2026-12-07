cmake_minimum_required(VERSION 3.20)

project(LSEG_Flower_Exchange)

set(CMAKE_CXX_STANDARD 17)

# GoogleTest setup
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()

set(HEADER_FILES
        include/core/order.h
        include/core/execution_report.h
        include/core/exchange_system.h
        include/core/order_book.h
        include/core/order_book_side.h
        include/input/input.h
        include/output/output.h
)

# Main executable
add_executable(LSEG_Flower_Exchange
        ${HEADER_FILES}
        src/main.cpp
        src/core/order.cpp
        src/core/execution_report.cpp
        src/core/order_book.cpp
        src/core/exchange_system.cpp
        src/input/input.cpp
        src/output/output.cpp
)

target_include_directories(LSEG_Flower_Exchange PRIVATE include)

# Shared source files for tests
set(SRC_FILES
        src/core/order.cpp
        src/core/execution_report.cpp
        src/core/order_book.cpp
        src/core/exchange_system.cpp
        src/input/input.cpp
        src/output/output.cpp
)

# Tests
add_executable(test_order tests/unit_tests/test_order.cpp ${HEADER_FILES} ${SRC_FILES})
target_link_libraries(test_order gtest_main)
target_include_directories(test_order PRIVATE include)
add_test(NAME test_order COMMAND test_order)

add_executable(test_order_book tests/unit_tests/test_order_book.cpp ${HEADER_FILES} ${SRC_FILES})
target_link_libraries(test_order_book gtest_main)
target_include_directories(test_order_book PRIVATE include)
add_test(NAME test_order_book COMMAND test_order_book)

add_executable(test_execution_report tests/unit_tests/test_execution_report.cpp ${HEADER_FILES} ${SRC_FILES})
target_link_libraries(test_execution_report gtest_main)
target_include_directories(test_execution_report PRIVATE include)
add_test(NAME test_execution_report COMMAND test_execution_report)

add_executable(test_exchange_system tests/unit_tests/test_exchange_system.cpp ${HEADER_FILES} ${SRC_FILES})
target_link_libraries(test_exchange_system gtest_main)
target_include_directories(test_exchange_system PRIVATE include)
add_test(NAME test_exchange_system COMMAND test_exchange_system)

add_executable(test_input tests/unit_tests/test_input.cpp ${HEADER_FILES} ${SRC_FILES})
target_link_libraries(test_input gtest_main)
target_include_directories(test_input PRIVATE include)
add_test(NAME test_input COMMAND test_input)

add_executable(test_output tests/unit_tests/test_output.cpp ${HEADER_FILES} ${SRC_FILES})
target_link_libraries(test_output gtest_main)
target_include_directories(test_output PRIVATE include)
add_test(NAME test_output COMMAND test_output)