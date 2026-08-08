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
#include "vertexnova/robot/kinematics/forward_kinematics.h"
#include "vertexnova/robot/model/robot_model.h"
#include "vertexnova/robot/state/action.h"
#include "vertexnova/robot/state/observation.h"

namespace vne {
namespace robot {

/**
 * @brief Abstract robot runtime backend (kinematic, sim, or real hardware).
 *
 * Physics engines (PhysX, Isaac) and real robots plug in here later.
 */
class VNE_ROBOT_API IRobotBackend {
   public:
    virtual ~IRobotBackend() = default;

    [[nodiscard]] virtual const RobotModel& model() const = 0;

    /** @brief Reset to a home/zero configuration (or provided state). */
    virtual void reset(const JointState* initial = nullptr) = 0;

    /** @brief Apply an action for dt_s seconds and advance internal time. */
    virtual void step(const Action& action, float dt_s) = 0;

    [[nodiscard]] virtual Observation observation() const = 0;
    [[nodiscard]] virtual const JointState& jointState() const = 0;
    [[nodiscard]] virtual const LinkPoseArray& linkPoses() const = 0;
    [[nodiscard]] virtual double time() const = 0;
};

}  // namespace robot
}  // namespace vne
