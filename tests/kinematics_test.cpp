/* ---------------------------------------------------------------------
 * Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License")
 * ----------------------------------------------------------------------
 */

#include <gtest/gtest.h>

#include "vertexnova/robot/kinematics/forward_kinematics.h"
#include "vertexnova/robot/model/robot_model.h"
#include "vertexnova/robot/state/joint_state.h"

#include <cmath>

namespace {

constexpr float kEps = 1e-4f;

}  // namespace

TEST(ForwardKinematics, Planar2LinkZeroConfig) {
    const float l1 = 1.0f;
    const float l2 = 0.5f;
    const auto model = vne::robot::RobotModel::makePlanar2Link(l1, l2);
    vne::robot::JointState q(model.dofCount());
    q.setZero();

    vne::robot::LinkPoseArray poses;
    ASSERT_TRUE(vne::robot::ForwardKinematics::compute(model, q, poses));

    // EE is last link
    const auto& ee = poses.poses.back().translation();
    EXPECT_NEAR(ee.x(), l1 + l2, kEps);
    EXPECT_NEAR(ee.y(), 0.0f, kEps);
    EXPECT_NEAR(ee.z(), 0.0f, kEps);
}

TEST(ForwardKinematics, Planar2LinkShoulder90) {
    const float l1 = 1.0f;
    const float l2 = 1.0f;
    const auto model = vne::robot::RobotModel::makePlanar2Link(l1, l2);
    vne::robot::JointState q(model.dofCount());
    q[0] = static_cast<float>(M_PI_2);
    q[1] = 0.0f;

    vne::robot::LinkPoseArray poses;
    ASSERT_TRUE(vne::robot::ForwardKinematics::compute(model, q, poses));

    const auto& ee = poses.poses.back().translation();
    EXPECT_NEAR(ee.x(), 0.0f, kEps);
    EXPECT_NEAR(ee.y(), l1 + l2, kEps);
}

TEST(ForwardKinematics, Serial6DofZero) {
    const auto model = vne::robot::RobotModel::makeSerial6Dof(0.2f);
    vne::robot::JointState q(model.dofCount());
    q.setZero();
    vne::robot::LinkPoseArray poses;
    ASSERT_TRUE(vne::robot::ForwardKinematics::compute(model, q, poses));
    EXPECT_EQ(poses.poses.size(), model.linkCount());
}
