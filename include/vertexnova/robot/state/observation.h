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

#include "vertexnova/robot/export.h"
#include "vertexnova/robot/state/action.h"
#include "vertexnova/robot/state/joint_state.h"

#include <cstdint>
#include <string>
#include <vector>

namespace vne {
namespace robot {

/** @brief Optional camera frame stub (path or raw bytes; GPU upload is caller's job). */
struct CameraFrame {
    std::string name;
    std::string path;  // empty if using buffer
    std::vector<std::uint8_t> buffer;
    int width = 0;
    int height = 0;
    int channels = 0;
};

/**
 * @brief Robot observation for a control step (proprio + optional images).
 *
 * Shaped for LeRobotDataset mapping: state ≈ joint positions, images optional.
 */
struct VNE_ROBOT_API Observation {
    JointState joint;
    std::vector<CameraFrame> images;
    double timestamp_s = 0.0;
};

/** @brief One discrete control-cycle record. */
struct ControlStep {
    Observation observation;
    Action action;
    double dt_s = 0.0;
};

}  // namespace robot
}  // namespace vne
