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
#include "vertexnova/robot/state/observation.h"

#include <memory>
#include <string>

namespace vne {
namespace robot {

/**
 * @brief Policy inference interface (training stays in Python / LeRobot).
 *
 * Future backends: ONNX Runtime, TorchScript, or a Python sidecar process.
 */
class VNE_ROBOT_API IPolicy {
   public:
    virtual ~IPolicy() = default;

    [[nodiscard]] virtual const std::string& name() const = 0;
    [[nodiscard]] virtual Action predict(const Observation& observation) = 0;
};

/** @brief Policy that echoes zeros (or copies joint state as position targets). */
class VNE_ROBOT_API StubPolicy final : public IPolicy {
   public:
    enum class Mode {
        Zero,
        HoldObservation,
    };

    explicit StubPolicy(Mode mode = Mode::Zero, std::string name = "stub");

    [[nodiscard]] const std::string& name() const override { return name_; }
    [[nodiscard]] Action predict(const Observation& observation) override;

   private:
    Mode mode_;
    std::string name_;
};

/**
 * @brief Placeholder for ONNX / external inference.
 *
 * Construction succeeds; predict() throws until a runtime is wired.
 */
class VNE_ROBOT_API OnnxPolicyStub final : public IPolicy {
   public:
    explicit OnnxPolicyStub(std::string model_path);

    [[nodiscard]] const std::string& name() const override { return name_; }
    [[nodiscard]] const std::string& modelPath() const noexcept { return model_path_; }
    [[nodiscard]] Action predict(const Observation& observation) override;

   private:
    std::string model_path_;
    std::string name_;
};

[[nodiscard]] VNE_ROBOT_API std::unique_ptr<IPolicy> makeStubPolicy(StubPolicy::Mode mode = StubPolicy::Mode::Zero);

}  // namespace robot
}  // namespace vne
