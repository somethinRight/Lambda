add_library(lambda_core STATIC
    src/core.cpp
    src/math/determinism.cpp
    src/math/vector3.cpp
    include/lambda/core.hpp
    include/lambda/math/determinism.hpp
    include/lambda/math/vector3.hpp
)

target_compile_features(lambda_core PUBLIC
    cxx_std_23
)

target_include_directories(lambda_core
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

if(MSVC)
    target_compile_options(lambda_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(lambda_core PRIVATE -Wall -Wextra -Wpedantic)
endif()
