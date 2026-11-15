cmake_minimum_required(VERSION 3.16)
project(aluminium VERSION 1.0.0 LANGUAGES C)

set(ALUMINIUM_C_STANDARD 11 CACHE STRING "C standard")
set(ALUMINIUM_ENABLE_TESTS OFF CACHE BOOL "Build test programs")
set(ALUMINIUM_BACKEND_AXIOME OFF CACHE BOOL "Enable axiomeOS custom driver backend")
set(ALUMINIUM_BACKEND_SOFTWARE OFF CACHE BOOL "Enable software rasterizer backend")
set(ALUMINIUM_BACKEND_VULKAN OFF CACHE BOOL "Enable Vulkan backend")
set(ALUMINIUM_BACKEND_OPENGL OFF CACHE BOOL "Enable OpenGL backend")

include(GenerateExportHeader)

add_library(aluminium
    src/core.c
    src/backend.c
    src/sync.c
    src/ext.c
)

target_include_directories(aluminium PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(aluminium PUBLIC c_std_${ALUMINIUM_C_STANDARD})
target_compile_options(aluminium PRIVATE -Wall -Wextra -Wpedantic)

generate_export_header(aluminium
    BASE_NAME aluminium
    EXPORT_MACRO_NAME ALUMINIUM_API
)

if(ALUMINIUM_BACKEND_AXIOME)
    add_subdirectory(backends/axiome)
endif()

if(ALUMINIUM_BACKEND_SOFTWARE)
    add_subdirectory(backends/software)
endif()

if(ALUMINIUM_BACKEND_VULKAN)
    add_subdirectory(backends/vulkan)
endif()

if(ALUMINIUM_BACKEND_OPENGL)
    add_subdirectory(backends/opengl)
endif()

if(ALUMINIUM_ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

install(TARGETS aluminium DESTINATION lib)
install(DIRECTORY include/ DESTINATION include)
