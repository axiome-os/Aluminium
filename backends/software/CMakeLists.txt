add_library(aluminium_backend_software MODULE
    aluminium_software.c
)

target_include_directories(aluminium_backend_software PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include/aluminium
)

target_compile_features(aluminium_backend_software PUBLIC c_std_11)
target_compile_options(aluminium_backend_software PRIVATE -Wall -Wextra -Wpedantic)
