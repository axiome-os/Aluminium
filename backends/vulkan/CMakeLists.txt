add_library(aluminium_backend_vulkan MODULE
    aluminium_vulkan.c
)

target_include_directories(aluminium_backend_vulkan PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include/aluminium
)

target_compile_features(aluminium_backend_vulkan PUBLIC c_std_11)
target_compile_options(aluminium_backend_vulkan PRIVATE -Wall -Wextra -Wpedantic)

find_package(Vulkan)
if(Vulkan_FOUND)
    target_link_libraries(aluminium_backend_vulkan PRIVATE Vulkan::Vulkan)
endif()
