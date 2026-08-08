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

#include "vertexnova/robot/control/joint_limits.h"

#include <algorithm>
#include <cmath>

namespace vne {
namespace robot {

bool JointLimitHelper::clampPositions(const RobotModel& model, JointState& q) {
    if (q.size() != model.dofCount()) {
        return false;
    }
    bool changed = false;
    for (std::size_t dof = 0; dof < model.dofCount(); ++dof) {
        const JointIndex ji = model.jointForDof(static_cast<DofIndex>(dof));
        if (ji == kInvalidJoint) {
            continue;
        }
        const JointLimits& lim = model.joints()[static_cast<std::size_t>(ji)].limits;
        const float before = q[dof];
        q[dof] = std::clamp(before, lim.lower, lim.upper);
        if (q[dof] != before) {
            changed = true;
        }
    }
    return changed;
}

bool JointLimitHelper::applyVelocityLimit(const RobotModel& model,
                                          const JointState& previous,
                                          JointState& next,
                                          float dt_s) {
    if (next.size() != model.dofCount() || previous.size() != model.dofCount()) {
        return false;
    }
    bool changed = clampPositions(model, next);
    if (dt_s <= 0.0f) {
        return changed;
    }
    for (std::size_t dof = 0; dof < model.dofCount(); ++dof) {
        const JointIndex ji = model.jointForDof(static_cast<DofIndex>(dof));
        if (ji == kInvalidJoint) {
            continue;
        }
        const float max_vel = model.joints()[static_cast<std::size_t>(ji)].limits.max_velocity;
        if (!std::isfinite(max_vel) || max_vel <= 0.0f) {
            continue;
        }
        const float max_delta = max_vel * dt_s;
        const float delta = next[dof] - previous[dof];
        if (std::fabs(delta) > max_delta) {
            next[dof] = previous[dof] + std::copysign(max_delta, delta);
            changed = true;
        }
        if (next.velocities().size() == next.size()) {
            next.velocities()[dof] = (next[dof] - previous[dof]) / dt_s;
        }
    }
    return clampPositions(model, next) || changed;
}

}  // namespace robot
}  // namespace vne
