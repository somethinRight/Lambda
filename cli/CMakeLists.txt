add_executable(lambda_cli
    src/main.cpp
    # Add additional CLI .cpp files here
)

target_include_directories(lambda_cli PRIVATE
    include
)

target_link_libraries(lambda_cli PRIVATE
    lambda_core
)

# Output binary named 'lambda' (or 'lambda.exe' on Windows)
set_target_properties(lambda_cli PROPERTIES
    OUTPUT_NAME "lambda"
)
