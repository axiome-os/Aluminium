add_executable(aluminium_smoke_test smoke_test.c)

target_link_libraries(aluminium_smoke_test PRIVATE aluminium)

target_include_directories(aluminium_smoke_test PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
    ${CMAKE_CURRENT_SOURCE_DIR}/../include/aluminium
)

target_compile_features(aluminium_smoke_test PRIVATE c_std_11)

add_test(NAME aluminium_smoke_test COMMAND aluminium_smoke_test)
