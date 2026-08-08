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

#include "vertexnova/robot/viz/pose_sync.h"

namespace vne {
namespace robot {
namespace viz {

void PoseSync::copyWorldMatrices(const LinkPoseArray& poses, std::vector<math::Mat4x4f>& out_world) {
    out_world = poses.poses;
}

void PoseSync::forEach(const LinkPoseArray& poses, const PoseCallback& fn) {
    if (!fn) {
        return;
    }
    for (std::size_t i = 0; i < poses.poses.size(); ++i) {
        fn(static_cast<LinkIndex>(i), poses.poses[i]);
    }
}

math::Vec3f PoseSync::translation(const math::Mat4x4f& pose) noexcept {
    return pose.translation();
}

}  // namespace viz
}  // namespace robot
}  // namespace vne
