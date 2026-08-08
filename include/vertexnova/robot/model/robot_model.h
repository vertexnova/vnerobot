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
#include "vertexnova/robot/model/types.h"

#include <string>
#include <vector>

namespace vne {
namespace robot {

/** @brief Rigid body link in the kinematic tree. */
struct Link {
    std::string name;
};

/**
 * @brief Joint connecting a parent link to a child link.
 *
 * Transform chain (parent → child):
 *   T_parent_child(q) = origin * joint_motion(q)
 * where joint_motion is R(axis, q) for revolute, translate(axis * q) for prismatic,
 * and identity for fixed.
 */
struct Joint {
    std::string name;
    JointType type = JointType::Fixed;
    LinkIndex parent_link = kInvalidLink;
    LinkIndex child_link = kInvalidLink;
    math::Mat4x4f origin = math::Mat4x4f::identity();
    math::Vec3f axis{0.0f, 0.0f, 1.0f};
    JointLimits limits{};
};

/**
 * @brief Hand-authored kinematic robot model (serial or tree; no URDF yet).
 *
 * Links and joints are stored in indexable arrays. Joints must be listed in
 * topological order (parent before child). Actuated DOFs are the non-fixed joints
 * in joint-array order.
 */
class VNE_ROBOT_API RobotModel {
   public:
    RobotModel() = default;

    [[nodiscard]] const std::string& name() const noexcept { return name_; }
    void setName(std::string name) { name_ = std::move(name); }

    [[nodiscard]] const math::Mat4x4f& baseTransform() const noexcept { return base_transform_; }
    void setBaseTransform(const math::Mat4x4f& t) noexcept { base_transform_ = t; }

    [[nodiscard]] LinkIndex rootLink() const noexcept { return root_link_; }
    void setRootLink(LinkIndex index) noexcept { root_link_ = index; }

    [[nodiscard]] const std::vector<Link>& links() const noexcept { return links_; }
    [[nodiscard]] const std::vector<Joint>& joints() const noexcept { return joints_; }

    [[nodiscard]] LinkIndex addLink(std::string name);
    [[nodiscard]] JointIndex addJoint(Joint joint);

    [[nodiscard]] std::size_t linkCount() const noexcept { return links_.size(); }
    [[nodiscard]] std::size_t jointCount() const noexcept { return joints_.size(); }
    [[nodiscard]] std::size_t dofCount() const noexcept { return dof_count_; }

    /** @brief DOF index for an actuated joint, or kInvalidDof if fixed/unknown. */
    [[nodiscard]] DofIndex dofIndex(JointIndex joint) const noexcept;

    /** @brief Joint index for a DOF, or kInvalidJoint if out of range. */
    [[nodiscard]] JointIndex jointForDof(DofIndex dof) const noexcept;

    /** @brief Rebuild DOF mapping after joints are added. Called automatically by addJoint. */
    void rebuildDofMap();

    /**
     * @brief Build a planar 2-link arm in the XY plane (revolute Z joints).
     * Links: base, link1, link2. DOFs: 2.
     */
    [[nodiscard]] static RobotModel makePlanar2Link(float l1, float l2);

    /**
     * @brief Build a simple 6-DOF serial arm (all revolute Z then alternating axes).
     * Useful for smoke tests; dimensions are in meters.
     */
    [[nodiscard]] static RobotModel makeSerial6Dof(float segment_length = 0.2f);

   private:
    std::string name_;
    math::Mat4x4f base_transform_ = math::Mat4x4f::identity();
    LinkIndex root_link_ = kInvalidLink;
    std::vector<Link> links_;
    std::vector<Joint> joints_;
    std::vector<DofIndex> joint_to_dof_;
    std::vector<JointIndex> dof_to_joint_;
    std::size_t dof_count_ = 0;
};

}  // namespace robot
}  // namespace vne
