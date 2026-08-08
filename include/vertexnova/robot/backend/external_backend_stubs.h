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

#include <stdexcept>
#include <string>

namespace vne {
namespace robot {

/**
 * @brief Placeholder for a future real-robot backend (e.g. SO-ARM bus).
 *
 * All methods throw until a concrete hardware adapter is implemented.
 */
class VNE_ROBOT_API RealRobotBackendStub final : public IRobotBackend {
   public:
    explicit RealRobotBackendStub(RobotModel model, std::string device_id = {});

    [[nodiscard]] const RobotModel& model() const override { return model_; }
    void reset(const JointState* initial = nullptr) override;
    void step(const Action& action, float dt_s) override;
    [[nodiscard]] Observation observation() const override;
    [[nodiscard]] const JointState& jointState() const override;
    [[nodiscard]] const LinkPoseArray& linkPoses() const override;
    [[nodiscard]] double time() const override;

    [[nodiscard]] const std::string& deviceId() const noexcept { return device_id_; }

   private:
    [[noreturn]] static void notImplemented(const char* what);

    RobotModel model_;
    std::string device_id_;
    JointState state_;
    LinkPoseArray poses_;
};

/**
 * @brief Placeholder for an external sim process (Isaac Sim, PhysX/`vnesim`).
 *
 * Intended to talk over IPC/socket later; currently throws on use.
 */
class VNE_ROBOT_API ExternalSimBackendStub final : public IRobotBackend {
   public:
    explicit ExternalSimBackendStub(RobotModel model, std::string endpoint = "isaac://localhost");

    [[nodiscard]] const RobotModel& model() const override { return model_; }
    void reset(const JointState* initial = nullptr) override;
    void step(const Action& action, float dt_s) override;
    [[nodiscard]] Observation observation() const override;
    [[nodiscard]] const JointState& jointState() const override;
    [[nodiscard]] const LinkPoseArray& linkPoses() const override;
    [[nodiscard]] double time() const override;

    [[nodiscard]] const std::string& endpoint() const noexcept { return endpoint_; }

   private:
    [[noreturn]] static void notImplemented(const char* what);

    RobotModel model_;
    std::string endpoint_;
    JointState state_;
    LinkPoseArray poses_;
};

}  // namespace robot
}  // namespace vne
