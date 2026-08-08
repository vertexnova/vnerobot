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

#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>

namespace vne {
namespace robot {

/** @brief Index of a link in RobotModel::links. */
using LinkIndex = std::int32_t;

/** @brief Index of a joint in RobotModel::joints. */
using JointIndex = std::int32_t;

/** @brief Index into the actuated (non-fixed) joint position vector. */
using DofIndex = std::int32_t;

inline constexpr LinkIndex kInvalidLink = -1;
inline constexpr JointIndex kInvalidJoint = -1;
inline constexpr DofIndex kInvalidDof = -1;

/** @brief Joint actuation type. */
enum class JointType : std::uint8_t {
    Fixed = 0,
    Revolute,
    Prismatic,
};

/** @brief Soft position limits for an actuated joint. */
struct JointLimits {
    float lower = -std::numeric_limits<float>::infinity();
    float upper = std::numeric_limits<float>::infinity();
    float max_velocity = std::numeric_limits<float>::infinity();
};

}  // namespace robot
}  // namespace vne
