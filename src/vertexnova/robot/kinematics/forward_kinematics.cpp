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

#include "vertexnova/robot/kinematics/forward_kinematics.h"

namespace vne {
namespace robot {

math::Mat4x4f ForwardKinematics::jointMotion(const Joint& joint, float q) {
    switch (joint.type) {
        case JointType::Revolute:
            return math::Mat4x4f::rotate(q, joint.axis);
        case JointType::Prismatic:
            return math::Mat4x4f::translate(joint.axis * q);
        case JointType::Fixed:
        default:
            return math::Mat4x4f::identity();
    }
}

bool ForwardKinematics::compute(const RobotModel& model, const JointState& q, LinkPoseArray& out) {
    if (model.linkCount() == 0 || model.rootLink() == kInvalidLink) {
        return false;
    }
    if (q.size() != model.dofCount()) {
        return false;
    }

    out.poses.assign(model.linkCount(), math::Mat4x4f::identity());
    out.poses[static_cast<std::size_t>(model.rootLink())] = model.baseTransform();

    for (JointIndex ji = 0; ji < static_cast<JointIndex>(model.jointCount()); ++ji) {
        const Joint& joint = model.joints()[static_cast<std::size_t>(ji)];
        if (joint.parent_link < 0 || joint.child_link < 0) {
            return false;
        }
        const std::size_t parent = static_cast<std::size_t>(joint.parent_link);
        const std::size_t child = static_cast<std::size_t>(joint.child_link);
        if (parent >= out.poses.size() || child >= out.poses.size()) {
            return false;
        }

        float qi = 0.0f;
        const DofIndex dof = model.dofIndex(ji);
        if (dof != kInvalidDof) {
            qi = q[static_cast<std::size_t>(dof)];
        }

        const math::Mat4x4f t_parent_child = joint.origin * jointMotion(joint, qi);
        out.poses[child] = out.poses[parent] * t_parent_child;
    }

    return true;
}

math::Mat4x4f ForwardKinematics::linkPose(const RobotModel& model, const JointState& q, LinkIndex link) {
    LinkPoseArray poses;
    if (!compute(model, q, poses)) {
        return math::Mat4x4f::identity();
    }
    if (link < 0 || static_cast<std::size_t>(link) >= poses.poses.size()) {
        return math::Mat4x4f::identity();
    }
    return poses.poses[static_cast<std::size_t>(link)];
}

}  // namespace robot
}  // namespace vne
