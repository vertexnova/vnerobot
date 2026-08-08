# VneRobot (`vne::robot`)

C++20 robotics domain library for VertexNova.

## Scope

**In scope:** robot model, forward kinematics, joint state / action / observation, kinematic backend, episode replay, policy inference hooks, viz pose sync helpers.

**Out of scope:** rendering (`vnegfx` / `vnerhi`), cameras/lights (`vnescene`), physics (`vnesim` / PhysX / Isaac). Those plug in via examples or `IRobotBackend` adapters.

## Modules

| Module | Header root |
|--------|-------------|
| Model | `vertexnova/robot/model/` |
| Kinematics | `vertexnova/robot/kinematics/` |
| State | `vertexnova/robot/state/` |
| Control | `vertexnova/robot/control/` |
| Backend | `vertexnova/robot/backend/` |
| Dataset | `vertexnova/robot/dataset/` |
| Policy | `vertexnova/robot/policy/` |
| Viz | `vertexnova/robot/viz/` |

Umbrella: `#include "vertexnova/robot/robot.h"`.

## Quick start

```cpp
#include "vertexnova/robot/robot.h"

auto model = vne::robot::RobotModel::makePlanar2Link(0.4f, 0.3f);
vne::robot::KinematicBackend backend(std::move(model));
backend.reset();

vne::robot::Action action;
action.type = vne::robot::ActionType::JointPosition;
action.joint.resize(2);
action.joint[0] = 0.5f;
backend.step(action, 0.02f);

auto worlds = std::vector<vne::math::Mat4x4f>{};
vne::robot::viz::PoseSync::copyWorldMatrices(backend.linkPoses(), worlds);
```

## See also

- [VISION.md](VISION.md) — project purpose
- [ARCHITECTURE.md](ARCHITECTURE.md) — design
- [ROADMAP.md](ROADMAP.md) — what comes next
- [lerobot_dataset_mapping.md](lerobot_dataset_mapping.md) — dataset bridge
- [README.md](README.md) — docs index
