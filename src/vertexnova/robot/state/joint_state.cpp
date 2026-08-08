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

#include "vertexnova/robot/state/joint_state.h"

#include <algorithm>

namespace vne {
namespace robot {

JointState::JointState(std::size_t dof_count) {
    resize(dof_count);
}

void JointState::resize(std::size_t dof_count) {
    positions_.assign(dof_count, 0.0f);
    velocities_.assign(dof_count, 0.0f);
}

void JointState::setZero() {
    std::fill(positions_.begin(), positions_.end(), 0.0f);
    std::fill(velocities_.begin(), velocities_.end(), 0.0f);
}

}  // namespace robot
}  // namespace vne
