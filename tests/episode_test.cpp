/* ---------------------------------------------------------------------
 * Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License")
 * ----------------------------------------------------------------------
 */

#include <gtest/gtest.h>

#include "vertexnova/robot/backend/kinematic_backend.h"
#include "vertexnova/robot/dataset/episode.h"

#ifndef VNE_ROBOT_TESTDATA_DIR
#define VNE_ROBOT_TESTDATA_DIR "."
#endif

TEST(Episode, LoadJsonStringAndReplay) {
    const char* json = R"({
      "id": "demo",
      "frames": [
        {"t": 0.0, "state": [0.0, 0.0], "action": [0.1, -0.1], "images": []},
        {"t": 0.05, "state": [0.1, -0.1], "action": [0.2, -0.2], "images": ["cam.png"]}
      ]
    })";

    vne::robot::Episode episode;
    std::string error;
    ASSERT_TRUE(vne::robot::Episode::loadJsonString(json, episode, &error)) << error;
    EXPECT_EQ(episode.id(), "demo");
    ASSERT_EQ(episode.size(), 2u);
    EXPECT_EQ(episode.frames()[1].image_paths.size(), 1u);

    vne::robot::KinematicBackend backend(vne::robot::RobotModel::makePlanar2Link(1.0f, 1.0f));
    backend.reset();
    vne::robot::EpisodePlayer player(episode);
    EXPECT_TRUE(player.step(backend));
    EXPECT_TRUE(player.step(backend));
    EXPECT_FALSE(player.step(backend));
    EXPECT_NEAR(backend.jointState()[0], 0.2f, 1e-5f);
}

TEST(Episode, LoadJsonFile) {
    vne::robot::Episode episode;
    std::string error;
    const std::string path = std::string(VNE_ROBOT_TESTDATA_DIR) + "/episodes/planar_demo.json";
    ASSERT_TRUE(vne::robot::Episode::loadJsonFile(path, episode, &error)) << error;
    EXPECT_FALSE(episode.empty());
}
