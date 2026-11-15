add_library(aluminium_backend_axiome MODULE
    aluminium_axiome.c
)

target_include_directories(aluminium_backend_axiome PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include/aluminium
)

target_compile_features(aluminium_backend_axiome PUBLIC c_std_11)
target_compile_options(aluminium_backend_axiome PRIVATE -Wall -Wextra -Wpedantic)

# On axiomeOS, this links against libc.sl and uses raw syscalls.
# On host, it's a stub that returns AL_ERROR_NOT_SUPPORTED.
