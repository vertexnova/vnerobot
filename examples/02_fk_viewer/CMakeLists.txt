#==============================================================================
# 02_fk_viewer: scrub joints, print / sync link poses (no hard vnegfx dep)
#==============================================================================

add_executable(example_02_fk_viewer main.cpp)

target_link_libraries(example_02_fk_viewer PRIVATE vne::robot vne::logging)

target_include_directories(example_02_fk_viewer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)

set_target_properties(example_02_fk_viewer PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/examples"
)
