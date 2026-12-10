cmake_minimum_required(VERSION 3.22)
cmake_policy(SET CMP0091 NEW)

# Force identical dynamic runtime across all targets and dependencies on Windows
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL" CACHE STRING "" FORCE)
    set(GODOTCPP_USE_STATIC_CPP OFF CACHE BOOL "" FORCE)
endif()

# Read centralized version manifest
set(VERSIONS_FILE "${CMAKE_CURRENT_SOURCE_DIR}/versions.json")
if(NOT EXISTS "${VERSIONS_FILE}")
    message(FATAL_ERROR "Missing versions.json at ${VERSIONS_FILE}")
endif()
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${VERSIONS_FILE}")

file(READ "${VERSIONS_FILE}" VERSIONS_JSON)
string(JSON LAMBDA_VERSION GET "${VERSIONS_JSON}" "framework_version")
string(JSON GODOT_VERSION GET "${VERSIONS_JSON}" "godot" "version")
string(JSON GODOT_FULL_TAG GET "${VERSIONS_JSON}" "godot" "full_tag")
string(JSON GODOT_CPP_REPO GET "${VERSIONS_JSON}" "godot_cpp" "repository")
string(JSON GODOT_CPP_TAG GET "${VERSIONS_JSON}" "godot_cpp" "git_tag")

project(lambda
    VERSION ${LAMBDA_VERSION}
    DESCRIPTION "Lambda C++ Game Framework for Godot"
    LANGUAGES CXX
)

# Enable CTest at root so Visual Studio Test Explorer always finds CTestTestfile.cmake
enable_testing()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(BUILD_GODOT_EXTENSION "Fetch godot-cpp and build the GDExtension library" ON)
option(LAMBDA_BUILD_CLI "Build the Lambda CLI tool" ON)
option(LAMBDA_BUILD_TESTS "Build C++ unit and deterministic golden tests" ON)

add_compile_definitions(
    LAMBDA_VERSION="${LAMBDA_VERSION}"
    LAMBDA_GODOT_VERSION="${GODOT_VERSION}"
    LAMBDA_GODOT_FULL_TAG="${GODOT_FULL_TAG}"
)

add_subdirectory(core)

if(LAMBDA_BUILD_CLI AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/cli/CMakeLists.txt")
    add_subdirectory(cli)
endif()

if(BUILD_GODOT_EXTENSION AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extension/CMakeLists.txt")
    add_subdirectory(extension)

    set(GDEXT_TEMPLATE "${CMAKE_CURRENT_SOURCE_DIR}/addons/lambda/lambda.gdextension.in")
    if(EXISTS "${GDEXT_TEMPLATE}")
        configure_file(
            "${GDEXT_TEMPLATE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/addons/lambda/lambda.gdextension"
            @ONLY
        )
    endif()
endif()

if(LAMBDA_BUILD_TESTS AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
