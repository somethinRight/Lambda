cmake_minimum_required(VERSION 3.20)

project(Lambda LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(core)

add_executable(lambda_cli cli/main.cpp)
target_link_libraries(lambda_cli PRIVATE lambda_core)

include(CTest)

if(BUILD_TESTING)
    add_executable(lambda_core_tests tests/test_core.cpp)
    target_link_libraries(lambda_core_tests PRIVATE lambda_core)
    add_test(NAME lambda_core_version COMMAND lambda_core_tests)
endif()