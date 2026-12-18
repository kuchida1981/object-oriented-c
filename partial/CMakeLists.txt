add_library(partial_oop STATIC
    src/partial_mem_stream.c
    src/partial_logger.c
)

target_include_directories(partial_oop PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(partial_oop PRIVATE ooc_warnings)

add_executable(test_partial_oop
    tests/test_partial_oop.c
)

target_link_libraries(test_partial_oop PRIVATE
    partial_oop
    ooc_test_harness
    ooc_warnings
)

add_test(NAME partial_oop_tests COMMAND test_partial_oop)

add_executable(demo_partial
    examples/demo_partial.c
)

target_link_libraries(demo_partial PRIVATE
    partial_oop
    ooc_warnings
)
