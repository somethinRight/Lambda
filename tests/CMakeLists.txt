include(FetchContent)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/catch2
    GIT_TAG        v3.8.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(Catch2)
include(Catch)

# 1. Auto-discovered unit tests (all tests/core/**/*.cpp except golden test)
file(GLOB_RECURSE CORE_UNIT_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.cpp"
)
list(FILTER CORE_UNIT_SOURCES EXCLUDE REGEX "test_math_golden\\.cpp$")

add_executable(lambda_core_tests
    test_harness.hpp
    ${CORE_UNIT_SOURCES}
)

target_include_directories(lambda_core_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(lambda_core_tests PRIVATE
    lambda_core
    Catch2::Catch2WithMain
)

set_target_properties(lambda_core_tests PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release"
)

# PRE_TEST ensures Visual Studio Test Explorer & CTest discover all cases reliably
catch_discover_tests(lambda_core_tests
    DISCOVERY_MODE PRE_TEST
)

# 2. Standalone deterministic golden output executable
file(GLOB_RECURSE GOLDEN_SOURCE CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/**/test_math_golden.cpp"
)

if(GOLDEN_SOURCE)
    add_executable(lambda_math_golden_tests ${GOLDEN_SOURCE})
    target_link_libraries(lambda_math_golden_tests PRIVATE lambda_core)

    set_target_properties(lambda_math_golden_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
        RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/Debug"
        RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/Release"
    )

    add_test(NAME lambda_math_golden_tests COMMAND lambda_math_golden_tests)
endif()
