add_library(ooc_full SHARED
    src/ooc_stream.c
    src/ooc_mem_stream.c
    src/ooc_ring_stream.c
    src/ooc_null_stream.c
    src/ooc_formatter.c
    src/ooc_logger.c
    src/ooc_static_poly.c
)

target_compile_definitions(ooc_full PRIVATE OOC_FULL_BUILDING)

set_target_properties(ooc_full PROPERTIES
    C_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN YES
)

target_include_directories(ooc_full PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(ooc_full PRIVATE ooc_warnings)

add_executable(test_full_oop
    tests/test_full_oop.c
)

target_link_libraries(test_full_oop PRIVATE
    ooc_full
    ooc_test_harness
    ooc_warnings
)

add_test(NAME full_oop_tests COMMAND test_full_oop)

add_executable(demo_full
    examples/demo_full.c
)

target_link_libraries(demo_full PRIVATE
    ooc_full
    ooc_warnings
)
