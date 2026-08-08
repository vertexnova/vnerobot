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

#include "vertexnova/robot/export.h"
#include "vertexnova/robot/state/joint_state.h"

#include <cstdint>

namespace vne {
namespace robot {

/** @brief How an Action should be interpreted by a backend. */
enum class ActionType : std::uint8_t {
    JointPosition = 0,
    JointVelocity,
};

/**
 * @brief Control command aligned with LeRobot-style action vectors.
 *
 * For JointPosition, `joint` holds absolute targets in DOF order.
 * For JointVelocity, `joint` holds velocity commands (rad/s or m/s).
 */
struct VNE_ROBOT_API Action {
    ActionType type = ActionType::JointPosition;
    JointState joint;
};

}  // namespace robot
}  // namespace vne
