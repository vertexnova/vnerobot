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
#include <vector>

namespace vne {
namespace robot {

/** @brief Actuated joint positions (and optional velocities) in DOF order. */
class VNE_ROBOT_API JointState {
   public:
    JointState() = default;
    explicit JointState(std::size_t dof_count);

    void resize(std::size_t dof_count);
    [[nodiscard]] std::size_t size() const noexcept { return positions_.size(); }
    [[nodiscard]] bool empty() const noexcept { return positions_.empty(); }

    [[nodiscard]] std::vector<float>& positions() noexcept { return positions_; }
    [[nodiscard]] const std::vector<float>& positions() const noexcept { return positions_; }
    [[nodiscard]] std::vector<float>& velocities() noexcept { return velocities_; }
    [[nodiscard]] const std::vector<float>& velocities() const noexcept { return velocities_; }

    [[nodiscard]] float& operator[](std::size_t i) { return positions_[i]; }
    [[nodiscard]] float operator[](std::size_t i) const { return positions_[i]; }

    void setZero();

   private:
    std::vector<float> positions_;
    std::vector<float> velocities_;
};

}  // namespace robot
}  // namespace vne
