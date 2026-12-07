cmake_minimum_required(VERSION 3.20)
project(leapyear VERSION 0.1.0 LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(WARN_FLAGS -Wall -Wextra -Wpedantic -Werror)

add_library(leap STATIC src/leap.c)
target_include_directories(leap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(leap PRIVATE ${WARN_FLAGS})

add_executable(leap_cli src/main.c)
target_link_libraries(leap_cli PRIVATE leap)
target_compile_options(leap_cli PRIVATE ${WARN_FLAGS})

enable_testing()
add_executable(test_leap tests/test_leap.c)
target_link_libraries(test_leap PRIVATE leap)
target_compile_options(test_leap PRIVATE ${WARN_FLAGS})
add_test(NAME leap_rules COMMAND test_leap)
set_tests_properties(leap_rules PROPERTIES TIMEOUT 60)
