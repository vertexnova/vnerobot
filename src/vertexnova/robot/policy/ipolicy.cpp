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

#include "vertexnova/robot/policy/ipolicy.h"

#include <stdexcept>

namespace vne {
namespace robot {

StubPolicy::StubPolicy(Mode mode, std::string name) : mode_(mode), name_(std::move(name)) {}

Action StubPolicy::predict(const Observation& observation) {
    Action action;
    action.type = ActionType::JointPosition;
    switch (mode_) {
        case Mode::HoldObservation:
            action.joint = observation.joint;
            break;
        case Mode::Zero:
        default:
            action.joint.resize(observation.joint.size());
            action.joint.setZero();
            break;
    }
    return action;
}

OnnxPolicyStub::OnnxPolicyStub(std::string model_path)
    : model_path_(std::move(model_path)), name_("onnx_stub") {}

Action OnnxPolicyStub::predict(const Observation&) {
    throw std::runtime_error("OnnxPolicyStub::predict not implemented (wire ONNX Runtime later)");
}

std::unique_ptr<IPolicy> makeStubPolicy(StubPolicy::Mode mode) {
    return std::make_unique<StubPolicy>(mode);
}

}  // namespace robot
}  // namespace vne
