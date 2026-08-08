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

#include "common/logging_guard.h"
#include "vertexnova/robot/robot.h"

int main() {
    vne::robot::examples::LoggingGuard logging_guard;

    using namespace vne::robot;

    VNE_LOG_INFO << hello();
    VNE_LOG_INFO << "Version: " << get_version();

    const auto model = RobotModel::makePlanar2Link(0.3f, 0.25f);
    VNE_LOG_INFO << "Sample model '" << model.name() << "' DOFs=" << model.dofCount();

    return 0;
}
