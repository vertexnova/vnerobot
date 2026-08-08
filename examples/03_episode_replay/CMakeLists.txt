#==============================================================================
# 03_episode_replay: load JSON episode and replay on KinematicBackend
#==============================================================================

add_executable(example_03_episode_replay main.cpp)

target_link_libraries(example_03_episode_replay PRIVATE vne::robot vne::logging)

target_include_directories(example_03_episode_replay PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_compile_definitions(example_03_episode_replay PRIVATE
    VNE_ROBOT_TESTDATA_DIR="${PROJECT_SOURCE_DIR}/testdata"
)

set_target_properties(example_03_episode_replay PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/examples"
)
