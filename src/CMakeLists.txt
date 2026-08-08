#==============================================================================
# Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
# Licensed under the Apache License, Version 2.0 (the "License")
#
# Author:    Ajeet Singh Yadav
# Created:   August 2026
#
# Autodoc:   yes
#==============================================================================

set(SOURCE_FILES
    vertexnova/robot/robot.cpp
    vertexnova/robot/model/robot_model.cpp
    vertexnova/robot/state/joint_state.cpp
    vertexnova/robot/kinematics/forward_kinematics.cpp
    vertexnova/robot/control/joint_limits.cpp
    vertexnova/robot/backend/kinematic_backend.cpp
    vertexnova/robot/backend/external_backend_stubs.cpp
    vertexnova/robot/dataset/episode.cpp
    vertexnova/robot/policy/ipolicy.cpp
    vertexnova/robot/viz/pose_sync.cpp
)

set(HEADER_FILES
    ${VNE_INCLUDE_DIR}/vertexnova/robot/export.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/robot.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/model/types.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/model/robot_model.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/state/joint_state.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/state/action.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/state/observation.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/kinematics/forward_kinematics.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/control/joint_limits.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/backend/irobot_backend.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/backend/kinematic_backend.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/backend/external_backend_stubs.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/dataset/episode.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/policy/ipolicy.h
    ${VNE_INCLUDE_DIR}/vertexnova/robot/viz/pose_sync.h
)

# One library per build: static or shared, always named vnerobot (alias vne::robot).
if(VNE_ROBOT_LIB_TYPE STREQUAL "shared")
    set(_lib_type SHARED)
else()
    set(_lib_type STATIC)
endif()

add_library(vnerobot ${_lib_type} ${SOURCE_FILES} ${HEADER_FILES})

target_include_directories(vnerobot
    PUBLIC
        $<BUILD_INTERFACE:${VNE_INCLUDE_DIR}>
        $<BUILD_INTERFACE:${VNE_SRC_DIR}>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(vnerobot
    PUBLIC
        vne::robot::Warnings
        vne::robot::BuildSettings
        vne::math
)

if(TARGET vne::common)
    target_link_libraries(vnerobot PUBLIC vne::common)
endif()
if(TARGET vne::logging)
    target_link_libraries(vnerobot PUBLIC vne::logging)
endif()

target_compile_features(vnerobot PUBLIC cxx_std_20)

if(_lib_type STREQUAL "SHARED")
    target_compile_definitions(vnerobot
        PRIVATE VNE_ROBOT_BUILDING_DLL
        INTERFACE VNE_ROBOT_DLL
    )
endif()

add_library(vne::robot ALIAS vnerobot)

source_group("Sources" FILES ${SOURCE_FILES})
source_group(TREE ${VNE_INCLUDE_DIR} PREFIX "Headers" FILES ${HEADER_FILES})
