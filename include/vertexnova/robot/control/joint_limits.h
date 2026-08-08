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
#include "vertexnova/robot/model/robot_model.h"
#include "vertexnova/robot/state/joint_state.h"

namespace vne {
namespace robot {

/** @brief Soft clamp joint positions (and optional velocity rate limit). */
class VNE_ROBOT_API JointLimitHelper {
   public:
    /** @brief Clamp each DOF position to its joint limits. Returns true if any value changed. */
    static bool clampPositions(const RobotModel& model, JointState& q);

    /**
     * @brief Rate-limit position change from previous state.
     * @param dt_s Timestep in seconds; if <= 0, only position clamp is applied.
     */
    static bool applyVelocityLimit(const RobotModel& model,
                                   const JointState& previous,
                                   JointState& next,
                                   float dt_s);
};

}  // namespace robot
}  // namespace vne
