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

#include "vertexnova/robot/backend/external_backend_stubs.h"

namespace vne {
namespace robot {

RealRobotBackendStub::RealRobotBackendStub(RobotModel model, std::string device_id)
    : model_(std::move(model)), device_id_(std::move(device_id)) {
    state_.resize(model_.dofCount());
    poses_.poses.assign(model_.linkCount(), math::Mat4x4f::identity());
}

void RealRobotBackendStub::notImplemented(const char* what) {
    throw std::runtime_error(std::string("RealRobotBackendStub::") + what + " not implemented");
}

void RealRobotBackendStub::reset(const JointState*) {
    notImplemented("reset");
}

void RealRobotBackendStub::step(const Action&, float) {
    notImplemented("step");
}

Observation RealRobotBackendStub::observation() const {
    notImplemented("observation");
}

const JointState& RealRobotBackendStub::jointState() const {
    notImplemented("jointState");
}

const LinkPoseArray& RealRobotBackendStub::linkPoses() const {
    notImplemented("linkPoses");
}

double RealRobotBackendStub::time() const {
    notImplemented("time");
}

ExternalSimBackendStub::ExternalSimBackendStub(RobotModel model, std::string endpoint)
    : model_(std::move(model)), endpoint_(std::move(endpoint)) {
    state_.resize(model_.dofCount());
    poses_.poses.assign(model_.linkCount(), math::Mat4x4f::identity());
}

void ExternalSimBackendStub::notImplemented(const char* what) {
    throw std::runtime_error(std::string("ExternalSimBackendStub::") + what + " not implemented");
}

void ExternalSimBackendStub::reset(const JointState*) {
    notImplemented("reset");
}

void ExternalSimBackendStub::step(const Action&, float) {
    notImplemented("step");
}

Observation ExternalSimBackendStub::observation() const {
    notImplemented("observation");
}

const JointState& ExternalSimBackendStub::jointState() const {
    notImplemented("jointState");
}

const LinkPoseArray& ExternalSimBackendStub::linkPoses() const {
    notImplemented("linkPoses");
}

double ExternalSimBackendStub::time() const {
    notImplemented("time");
}

}  // namespace robot
}  // namespace vne
