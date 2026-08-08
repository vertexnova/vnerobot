#pragma once
/* ---------------------------------------------------------------------
 * Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License")
 *
 * Author:    Ajeet Singh Yadav
 * Created:   August 2026
 *
 * Autodoc:   yes
 * ----------------------------------------------------------------------
 */

/**
 * @file robot.h
 * @brief Umbrella header for VneRobot (vne::robot).
 *
 * Robotics domain library for VertexNova: model, FK, control types, backends,
 * dataset replay, and policy inference hooks. Rendering stays in vnegfx;
 * physics belongs in a future vnesim / external Isaac-PhysX backend.
 */

#include "vertexnova/robot/export.h"
#include "vertexnova/robot/model/robot_model.h"
#include "vertexnova/robot/model/types.h"
#include "vertexnova/robot/state/joint_state.h"
#include "vertexnova/robot/state/action.h"
#include "vertexnova/robot/state/observation.h"
#include "vertexnova/robot/kinematics/forward_kinematics.h"
#include "vertexnova/robot/control/joint_limits.h"
#include "vertexnova/robot/backend/irobot_backend.h"
#include "vertexnova/robot/backend/kinematic_backend.h"
#include "vertexnova/robot/backend/external_backend_stubs.h"
#include "vertexnova/robot/dataset/episode.h"
#include "vertexnova/robot/policy/ipolicy.h"
#include "vertexnova/robot/viz/pose_sync.h"

namespace vne {
namespace robot {

/** @brief Returns the project version string. */
VNE_ROBOT_API const char* get_version();

/** @brief Returns a greeting string. */
VNE_ROBOT_API const char* hello();

}  // namespace robot
}  // namespace vne
