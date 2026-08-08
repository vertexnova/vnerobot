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

#include "vertexnova/robot/model/robot_model.h"

namespace vne {
namespace robot {

LinkIndex RobotModel::addLink(std::string name) {
    const LinkIndex index = static_cast<LinkIndex>(links_.size());
    links_.push_back(Link{std::move(name)});
    if (root_link_ == kInvalidLink) {
        root_link_ = index;
    }
    return index;
}

JointIndex RobotModel::addJoint(Joint joint) {
    const JointIndex index = static_cast<JointIndex>(joints_.size());
    joints_.push_back(std::move(joint));
    rebuildDofMap();
    return index;
}

void RobotModel::rebuildDofMap() {
    joint_to_dof_.assign(joints_.size(), kInvalidDof);
    dof_to_joint_.clear();
    dof_count_ = 0;
    for (std::size_t i = 0; i < joints_.size(); ++i) {
        if (joints_[i].type == JointType::Fixed) {
            continue;
        }
        const DofIndex dof = static_cast<DofIndex>(dof_count_++);
        joint_to_dof_[i] = dof;
        dof_to_joint_.push_back(static_cast<JointIndex>(i));
    }
}

DofIndex RobotModel::dofIndex(JointIndex joint) const noexcept {
    if (joint < 0 || static_cast<std::size_t>(joint) >= joint_to_dof_.size()) {
        return kInvalidDof;
    }
    return joint_to_dof_[static_cast<std::size_t>(joint)];
}

JointIndex RobotModel::jointForDof(DofIndex dof) const noexcept {
    if (dof < 0 || static_cast<std::size_t>(dof) >= dof_to_joint_.size()) {
        return kInvalidJoint;
    }
    return dof_to_joint_[static_cast<std::size_t>(dof)];
}

RobotModel RobotModel::makePlanar2Link(float l1, float l2) {
    RobotModel model;
    model.setName("planar_2link");

    const LinkIndex base = model.addLink("base");
    const LinkIndex link1 = model.addLink("link1");
    const LinkIndex link2 = model.addLink("link2");
    model.setRootLink(base);

    Joint j1;
    j1.name = "joint1";
    j1.type = JointType::Revolute;
    j1.parent_link = base;
    j1.child_link = link1;
    j1.origin = math::Mat4x4f::identity();
    j1.axis = math::Vec3f{0.0f, 0.0f, 1.0f};
    j1.limits.lower = -3.14159265f;
    j1.limits.upper = 3.14159265f;
    j1.limits.max_velocity = 3.0f;
    (void)model.addJoint(j1);

    Joint j2;
    j2.name = "joint2";
    j2.type = JointType::Revolute;
    j2.parent_link = link1;
    j2.child_link = link2;
    j2.origin = math::Mat4x4f::translate(l1, 0.0f, 0.0f);
    j2.axis = math::Vec3f{0.0f, 0.0f, 1.0f};
    j2.limits.lower = -3.14159265f;
    j2.limits.upper = 3.14159265f;
    j2.limits.max_velocity = 3.0f;
    (void)model.addJoint(j2);

    // Tip frame as a fixed joint offset of l2 along link2 X.
    const LinkIndex ee = model.addLink("ee");
    Joint j_ee;
    j_ee.name = "ee_fixed";
    j_ee.type = JointType::Fixed;
    j_ee.parent_link = link2;
    j_ee.child_link = ee;
    j_ee.origin = math::Mat4x4f::translate(l2, 0.0f, 0.0f);
    (void)model.addJoint(j_ee);

    return model;
}

RobotModel RobotModel::makeSerial6Dof(float segment_length) {
    RobotModel model;
    model.setName("serial_6dof");

    const LinkIndex base = model.addLink("base");
    model.setRootLink(base);

    LinkIndex parent = base;
    const math::Vec3f axes[6] = {
        {0.0f, 0.0f, 1.0f},
        {0.0f, 1.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
        {0.0f, 1.0f, 0.0f},
        {1.0f, 0.0f, 0.0f},
    };

    for (int i = 0; i < 6; ++i) {
        const LinkIndex child = model.addLink("link" + std::to_string(i + 1));
        Joint j;
        j.name = "joint" + std::to_string(i + 1);
        j.type = JointType::Revolute;
        j.parent_link = parent;
        j.child_link = child;
        j.origin = (i == 0) ? math::Mat4x4f::identity()
                            : math::Mat4x4f::translate(0.0f, 0.0f, segment_length);
        j.axis = axes[i];
        j.limits.lower = -3.14159265f;
        j.limits.upper = 3.14159265f;
        j.limits.max_velocity = 2.0f;
        (void)model.addJoint(j);
        parent = child;
    }

    return model;
}

}  // namespace robot
}  // namespace vne
