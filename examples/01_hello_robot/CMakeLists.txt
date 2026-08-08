#==============================================================================
# 01_hello_robot Example: minimal vnerobot usage (hello, get_version)
#==============================================================================

add_executable(example_01_hello_robot main.cpp)

target_link_libraries(example_01_hello_robot PRIVATE vne::robot vne::logging)

target_include_directories(example_01_hello_robot PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)

set_target_properties(example_01_hello_robot PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/examples"
)
