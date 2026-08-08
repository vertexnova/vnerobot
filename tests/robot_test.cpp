/* ---------------------------------------------------------------------
 * Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License")
 * ----------------------------------------------------------------------
 */

#include <gtest/gtest.h>

#include <cstring>

#include "vertexnova/robot/robot.h"


TEST(RobotSmoke, VersionAndHello) {
    EXPECT_NE(vne::robot::get_version(), nullptr);
    EXPECT_GT(std::strlen(vne::robot::get_version()), 0u);
    EXPECT_STREQ(vne::robot::hello(), "Hello from VneRobot");
}

TEST(RobotModel, Planar2LinkDofCount) {
    const auto model = vne::robot::RobotModel::makePlanar2Link(1.0f, 1.0f);
    EXPECT_EQ(model.dofCount(), 2u);
    EXPECT_EQ(model.linkCount(), 4u);  // base, link1, link2, ee
    EXPECT_EQ(model.name(), "planar_2link");
}

TEST(RobotModel, Serial6Dof) {
    const auto model = vne::robot::RobotModel::makeSerial6Dof(0.2f);
    EXPECT_EQ(model.dofCount(), 6u);
    EXPECT_GE(model.linkCount(), 7u);
}
