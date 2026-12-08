cmake_minimum_required(VERSION 3.20)

project(Lambda LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(core)

add_executable(lambda_cli cli/main.cpp)
target_link_libraries(lambda_cli PRIVATE lambda_core)