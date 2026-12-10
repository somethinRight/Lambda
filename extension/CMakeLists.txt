include(FetchContent)

# Automatically use your 4.8-rc1 API dump if you placed it in extension/
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/extension_api.json")
    set(GODOTCPP_CUSTOM_API_FILE "${CMAKE_CURRENT_SOURCE_DIR}/extension_api.json" CACHE FILEPATH "" FORCE)
endif()

FetchContent_Declare(
    godot-cpp
    GIT_REPOSITORY ${GODOT_CPP_REPO}
    GIT_TAG        ${GODOT_CPP_TAG}
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(godot-cpp)

add_library(lambda_extension SHARED
    src/register_types.h
    src/register_types.cpp
)

target_include_directories(lambda_extension PRIVATE
    include
)

target_link_libraries(lambda_extension PRIVATE
    godot::cpp
    lambda_core
)

# Standardize output naming & drop binaries directly into addons/lambda/bin
set_target_properties(lambda_extension PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/addons/lambda/bin"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/addons/lambda/bin"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/addons/lambda/bin"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/addons/lambda/bin"
    LIBRARY_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}/addons/lambda/bin"
    LIBRARY_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}/addons/lambda/bin"
)
