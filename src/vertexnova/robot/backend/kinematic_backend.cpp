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

#include "vertexnova/robot/backend/kinematic_backend.h"
#include "vertexnova/robot/control/joint_limits.h"

namespace vne {
namespace robot {

KinematicBackend::KinematicBackend(RobotModel model) : model_(std::move(model)) {
    state_.resize(model_.dofCount());
    recomputeFk();
}

void KinematicBackend::reset(const JointState* initial) {
    if (initial && initial->size() == model_.dofCount()) {
        state_ = *initial;
    } else {
        state_.resize(model_.dofCount());
        state_.setZero();
    }
    if (apply_limits_) {
        JointLimitHelper::clampPositions(model_, state_);
    }
    time_s_ = 0.0;
    recomputeFk();
}

void KinematicBackend::step(const Action& action, float dt_s) {
    JointState previous = state_;
    if (action.joint.size() != model_.dofCount()) {
        return;
    }

    switch (action.type) {
        case ActionType::JointPosition:
            state_ = action.joint;
            // Absolute position targets: clamp only (no rate limit) so replay/setpoints apply fully.
            if (apply_limits_) {
                JointLimitHelper::clampPositions(model_, state_);
            }
            break;
        case ActionType::JointVelocity:
            for (std::size_t i = 0; i < state_.size(); ++i) {
                state_[i] += action.joint[i] * dt_s;
            }
            if (apply_limits_) {
                JointLimitHelper::applyVelocityLimit(model_, previous, state_, dt_s);
            }
            break;
    }
    time_s_ += static_cast<double>(dt_s);
    recomputeFk();
}

Observation KinematicBackend::observation() const {
    Observation obs;
    obs.joint = state_;
    obs.timestamp_s = time_s_;
    return obs;
}

void KinematicBackend::recomputeFk() {
    (void)ForwardKinematics::compute(model_, state_, poses_);
}

}  // namespace robot
}  // namespace vne
