/* ---------------------------------------------------------------------
 * Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License")
 * ----------------------------------------------------------------------
 */

#include <gtest/gtest.h>

#include "vertexnova/robot/backend/external_backend_stubs.h"
#include "vertexnova/robot/backend/kinematic_backend.h"
#include "vertexnova/robot/control/joint_limits.h"
#include "vertexnova/robot/viz/pose_sync.h"

TEST(KinematicBackend, StepPositionAndObserve) {
    auto model = vne::robot::RobotModel::makePlanar2Link(1.0f, 1.0f);
    vne::robot::KinematicBackend backend(std::move(model));
    backend.reset();

    vne::robot::Action action;
    action.type = vne::robot::ActionType::JointPosition;
    action.joint.resize(2);
    action.joint[0] = 0.5f;
    action.joint[1] = -0.25f;

    backend.step(action, 0.05f);
    const auto obs = backend.observation();
    EXPECT_NEAR(obs.joint[0], 0.5f, 1e-5f);
    EXPECT_NEAR(obs.joint[1], -0.25f, 1e-5f);
    EXPECT_GT(obs.timestamp_s, 0.0);
    EXPECT_EQ(backend.linkPoses().poses.size(), backend.model().linkCount());
}

TEST(JointLimits, Clamp) {
    auto model = vne::robot::RobotModel::makePlanar2Link(1.0f, 1.0f);
    vne::robot::JointState q(2);
    q[0] = 10.0f;
    q[1] = -10.0f;
    EXPECT_TRUE(vne::robot::JointLimitHelper::clampPositions(model, q));
    EXPECT_LE(q[0], model.joints()[0].limits.upper + 1e-5f);
    EXPECT_GE(q[1], model.joints()[1].limits.lower - 1e-5f);
}

TEST(PoseSync, CopyAndTranslate) {
    auto model = vne::robot::RobotModel::makePlanar2Link(1.0f, 0.5f);
    vne::robot::KinematicBackend backend(std::move(model));
    backend.reset();

    std::vector<vne::math::Mat4x4f> worlds;
    vne::robot::viz::PoseSync::copyWorldMatrices(backend.linkPoses(), worlds);
    ASSERT_FALSE(worlds.empty());
    const auto t = vne::robot::viz::PoseSync::translation(worlds.back());
    EXPECT_NEAR(t.x(), 1.5f, 1e-4f);
}

TEST(ExternalStubs, ThrowOnUse) {
    auto model = vne::robot::RobotModel::makePlanar2Link(1.0f, 1.0f);
    vne::robot::RealRobotBackendStub real(model, "so101");
    EXPECT_THROW(real.reset(), std::runtime_error);

    vne::robot::ExternalSimBackendStub sim(model, "isaac://localhost");
    EXPECT_THROW(sim.step(vne::robot::Action{}, 0.01f), std::runtime_error);
}
