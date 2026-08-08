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

#include "vertexnova/robot/backend/irobot_backend.h"

namespace vne {
namespace robot {

/**
 * @brief FK-only backend: joint targets update configuration; no contacts/physics.
 *
 * Suitable for visualization, dataset replay, and early policy bring-up.
 */
class VNE_ROBOT_API KinematicBackend final : public IRobotBackend {
   public:
    explicit KinematicBackend(RobotModel model);

    [[nodiscard]] const RobotModel& model() const override { return model_; }

    void reset(const JointState* initial = nullptr) override;
    void step(const Action& action, float dt_s) override;

    [[nodiscard]] Observation observation() const override;
    [[nodiscard]] const JointState& jointState() const override { return state_; }
    [[nodiscard]] const LinkPoseArray& linkPoses() const override { return poses_; }
    [[nodiscard]] double time() const override { return time_s_; }

    void setApplyLimits(bool enabled) noexcept { apply_limits_ = enabled; }
    [[nodiscard]] bool applyLimits() const noexcept { return apply_limits_; }

   private:
    void recomputeFk();

    RobotModel model_;
    JointState state_;
    LinkPoseArray poses_;
    double time_s_ = 0.0;
    bool apply_limits_ = true;
};

}  // namespace robot
}  // namespace vne
