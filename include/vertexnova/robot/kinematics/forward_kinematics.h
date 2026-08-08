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

#include "vertexnova/math/core/mat.h"
#include "vertexnova/robot/export.h"
#include "vertexnova/robot/model/robot_model.h"
#include "vertexnova/robot/state/joint_state.h"

#include <vector>

namespace vne {
namespace robot {

/** @brief World-frame poses for every link (indexed by LinkIndex). */
struct LinkPoseArray {
    std::vector<math::Mat4x4f> poses;
};

/**
 * @brief Compute forward kinematics for a RobotModel.
 *
 * Requires JointState::size() == model.dofCount().
 * Returns false and leaves out unchanged on size mismatch or empty model.
 */
class VNE_ROBOT_API ForwardKinematics {
   public:
    [[nodiscard]] static bool compute(const RobotModel& model,
                                      const JointState& q,
                                      LinkPoseArray& out);

    /** @brief Convenience: pose of a named link after FK, or identity if missing. */
    [[nodiscard]] static math::Mat4x4f linkPose(const RobotModel& model,
                                               const JointState& q,
                                               LinkIndex link);

    /** @brief Joint motion transform for a single joint value. */
    [[nodiscard]] static math::Mat4x4f jointMotion(const Joint& joint, float q);
};

}  // namespace robot
}  // namespace vne
