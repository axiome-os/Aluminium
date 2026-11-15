add_library(aluminium_backend_opengl MODULE
    aluminium_opengl.c
)

target_include_directories(aluminium_backend_opengl PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../../include/aluminium
)

target_compile_features(aluminium_backend_opengl PUBLIC c_std_11)
target_compile_options(aluminium_backend_opengl PRIVATE -Wall -Wextra -Wpedantic)

find_package(OpenGL)
if(OpenGL_FOUND)
    target_link_libraries(aluminium_backend_opengl PRIVATE OpenGL::GL)
endif()
