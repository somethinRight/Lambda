add_library(lambda_core STATIC
    src/core.cpp
)

target_include_directories(lambda_core
    PUBLIC include
)

target_compile_features(lambda_core PUBLIC 
    cxx_std_23
)

target_sources(lambda_core PRIVATE
    src/math/vector3.cpp
)

target_sources(lambda_core PRIVATE
    src/math/deterministic_math.cpp
)