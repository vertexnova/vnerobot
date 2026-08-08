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

/**
 * FK "viewer" without a hard vnegfx dependency.
 *
 * Animates a 2-link arm, syncs poses via viz::PoseSync, and prints EE position.
 * Wire `worlds[i]` into vnegfx entity transforms in a gfx sample when ready.
 */

#include "common/logging_guard.h"
#include "vertexnova/robot/robot.h"

#include <cmath>
#include <vector>

int main() {
    vne::robot::examples::LoggingGuard logging_guard;

    vne::robot::KinematicBackend backend(vne::robot::RobotModel::makePlanar2Link(0.4f, 0.3f));
    backend.reset();

    std::vector<vne::math::Mat4x4f> worlds;
    constexpr int kSteps = 36;
    for (int i = 0; i < kSteps; ++i) {
        const float t = static_cast<float>(i) / static_cast<float>(kSteps);
        vne::robot::Action action;
        action.type = vne::robot::ActionType::JointPosition;
        action.joint.resize(2);
        action.joint[0] = t * static_cast<float>(M_PI);
        action.joint[1] = -0.5f * t * static_cast<float>(M_PI);
        backend.step(action, 1.0f / 60.0f);

        vne::robot::viz::PoseSync::copyWorldMatrices(backend.linkPoses(), worlds);
        // Caller would: gfxEntity[i].setWorldMatrix(worlds[i]);
        const auto ee = vne::robot::viz::PoseSync::translation(worlds.back());
        VNE_LOG_INFO << "step=" << i << " ee=(" << ee.x() << ", " << ee.y() << ", " << ee.z() << ")";
    }

    VNE_LOG_INFO << "Synced " << worlds.size() << " link poses (ready for vnegfx PoseSync).";
    return 0;
}
