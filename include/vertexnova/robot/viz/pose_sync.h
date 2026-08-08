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

#include "vertexnova/math/core/mat.h"
#include "vertexnova/math/core/vec.h"
#include "vertexnova/robot/export.h"
#include "vertexnova/robot/kinematics/forward_kinematics.h"
#include "vertexnova/robot/model/types.h"

#include <cstddef>
#include <functional>
#include <vector>

namespace vne {
namespace robot {
namespace viz {

/**
 * @brief Maps FK link poses onto caller-owned transforms (no hard gfx dependency).
 *
 * A vnegfx / vnescene sample can set each entity's world matrix from `out_world`.
 * Core `vne::robot` stays free of vnegfx / vnerhi.
 */
class VNE_ROBOT_API PoseSync {
   public:
    using PoseCallback = std::function<void(LinkIndex link, const math::Mat4x4f& world)>;

    /** @brief Copy poses into a dense array (resized to poses.poses.size()). */
    static void copyWorldMatrices(const LinkPoseArray& poses, std::vector<math::Mat4x4f>& out_world);

    /** @brief Invoke callback for each link pose. */
    static void forEach(const LinkPoseArray& poses, const PoseCallback& fn);

    /**
     * @brief Extract translation from a pose matrix (column-major Mat4, translation in col 3).
     */
    [[nodiscard]] static math::Vec3f translation(const math::Mat4x4f& pose) noexcept;
};

}  // namespace viz
}  // namespace robot
}  // namespace vne
