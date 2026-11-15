add_library(aluminium_core
    core.c
    backend.c
    sync.c
    ext.c
)

target_include_directories(aluminium_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/aluminium
)

target_compile_features(aluminium_core PUBLIC c_std_11)
target_compile_options(aluminium_core PRIVATE -Wall -Wextra -Wpedantic)
