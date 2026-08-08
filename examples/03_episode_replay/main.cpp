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

#include "common/logging_guard.h"
#include "vertexnova/robot/robot.h"

#ifndef VNE_ROBOT_TESTDATA_DIR
#define VNE_ROBOT_TESTDATA_DIR "."
#endif

int main() {
    vne::robot::examples::LoggingGuard logging_guard;

    vne::robot::Episode episode;
    std::string error;
    const std::string path = std::string(VNE_ROBOT_TESTDATA_DIR) + "/episodes/planar_demo.json";
    if (!vne::robot::Episode::loadJsonFile(path, episode, &error)) {
        VNE_LOG_ERROR << "Failed to load episode: " << error;
        return 1;
    }

    vne::robot::KinematicBackend backend(vne::robot::RobotModel::makePlanar2Link(1.0f, 1.0f));
    backend.reset();

    auto policy = vne::robot::makeStubPolicy(vne::robot::StubPolicy::Mode::HoldObservation);

    vne::robot::EpisodePlayer player(episode);
    while (!player.finished()) {
        const auto* frame = player.current();
        if (frame) {
            // Demonstrate policy hook on the recorded observation shape
            vne::robot::Observation obs;
            obs.joint = frame->state;
            obs.timestamp_s = frame->timestamp_s;
            (void)policy->predict(obs);
        }
        player.step(backend);
        const auto ee = backend.linkPoses().poses.back().translation();
        VNE_LOG_INFO << "t=" << backend.time() << " q0=" << backend.jointState()[0]
                     << " ee_x=" << ee.x();
    }

    VNE_LOG_INFO << "Replayed episode '" << episode.id() << "' (" << episode.size() << " frames).";
    return 0;
}
