/* ---------------------------------------------------------------------
 * Copyright (c) 2026 Ajeet Singh Yadav. All rights reserved.
 * Licensed under the Apache License, Version 2.0 (the "License")
 * ----------------------------------------------------------------------
 */

#include <gtest/gtest.h>

#include "vertexnova/robot/policy/ipolicy.h"

TEST(StubPolicy, ZeroAndHold) {
    vne::robot::Observation obs;
    obs.joint.resize(2);
    obs.joint[0] = 1.0f;
    obs.joint[1] = 2.0f;

    vne::robot::StubPolicy zero(vne::robot::StubPolicy::Mode::Zero);
    auto a0 = zero.predict(obs);
    EXPECT_EQ(a0.joint.size(), 2u);
    EXPECT_FLOAT_EQ(a0.joint[0], 0.0f);

    vne::robot::StubPolicy hold(vne::robot::StubPolicy::Mode::HoldObservation);
    auto a1 = hold.predict(obs);
    EXPECT_FLOAT_EQ(a1.joint[1], 2.0f);
}

TEST(OnnxPolicyStub, Throws) {
    vne::robot::OnnxPolicyStub policy("model.onnx");
    vne::robot::Observation obs;
    obs.joint.resize(1);
    EXPECT_THROW(policy.predict(obs), std::runtime_error);
}
