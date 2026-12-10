cmake_minimum_required(VERSION 3.20)

project(Lambda LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(core)

if(MSVC)
    target_compile_options(lambda_core PRIVATE /fp:strict)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lambda_core PRIVATE 
        -fno-fast-math
        -ffp-contract=off
    )
endif()

add_executable(lambda_cli cli/main.cpp)
target_link_libraries(lambda_cli PRIVATE lambda_core)

include(CTest)

if(BUILD_TESTING)
    add_executable(lambda_core_tests "tests/test_core.cpp")
    add_executable(lambda_vector3_tests "tests/math/test_vector3.cpp")
    add_executable(lambda_deterministic_tests "tests/math/test_determinism.cpp")
    add_executable(lambda_trigonometry_tests "tests/math/test_trigonometry.cpp")
    add_executable(lambda_atan2_tests "tests/math/test_atan2.cpp")
    add_executable(lambda_math_golden_tests "tests/math/test_math_golden.cpp")


    target_link_libraries(lambda_core_tests PRIVATE lambda_core)
    target_link_libraries(lambda_vector3_tests PRIVATE lambda_core)
    target_link_libraries(lambda_deterministic_tests PRIVATE lambda_core)
    target_link_libraries(lambda_trigonometry_tests PRIVATE lambda_core)
    target_link_libraries(lambda_atan2_tests PRIVATE lambda_core)
    target_link_libraries(lambda_math_golden_tests PRIVATE lambda_core)

    add_test(NAME lambda_core_version COMMAND lambda_core_tests)
    add_test(NAME lambda_vector3 COMMAND lambda_vector3_tests)
    add_test(NAME lambda_deterministic COMMAND lambda_deterministic_tests)
    add_test(NAME lambda_trigonometry COMMAND lambda_trigonometry_tests)
    add_test(NAME lambda_atan2 COMMAND lambda_atan2_tests)

endif()