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

#include "vertexnova/robot/robot.h"
#include "config.h"

namespace vne {
namespace robot {

const char* get_version() {
    return PROJECT_VERSION;
}

const char* hello() {
    return "Hello from VneRobot";
}

}  // namespace robot
}  // namespace vne
