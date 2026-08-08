# Architecture

## Context

`vnerobot` (`vne::robot`) sits between learning stacks and the VertexNova engine:

```text
┌─────────────────────────────────────────────────────────────┐
│  Learn / train (external)                                   │
│  LeRobot · PyTorch · Isaac Lab · Hub datasets               │
└───────────────────────────┬─────────────────────────────────┘
                            │ episodes, ONNX / sidecar policies
┌───────────────────────────▼─────────────────────────────────┐
│  vnerobot  (this library)                                   │
│  model · kinematics · state/action/obs · control            │
│  IRobotBackend · Episode · IPolicy · viz::PoseSync          │
└─────────────┬─────────────────────────────┬─────────────────┘
              │ poses / obs                 │ step(action)
              ▼                             ▼
┌─────────────────────────┐     ┌─────────────────────────────┐
│  VertexNova viz         │     │  Backends                   │
│  vnescene → vnegfx      │     │  KinematicBackend (now)     │
│  → vnerhi               │     │  ExternalSim / Real (stubs) │
│  (examples / apps)      │     │  future vnesim / PhysX      │
└─────────────────────────┘     └─────────────────────────────┘
```

## Module map

Public headers live under `include/vertexnova/robot/`.

| Module | Responsibility | Key types |
|--------|----------------|-----------|
| `model/` | Kinematic tree: links, joints, limits, DOF map | `RobotModel`, `Joint`, `Link` |
| `kinematics/` | Forward kinematics | `ForwardKinematics`, `LinkPoseArray` |
| `state/` | Physical AI vectors | `JointState`, `Action`, `Observation`, `ControlStep` |
| `control/` | Safety / shaping of commands | `JointLimitHelper` |
| `backend/` | Runtime that advances the robot | `IRobotBackend`, `KinematicBackend`, stubs |
| `dataset/` | Episode load + replay | `Episode`, `EpisodeFrame`, `EpisodePlayer` |
| `policy/` | Inference only | `IPolicy`, `StubPolicy`, `OnnxPolicyStub` |
| `viz/` | Pose → caller transforms (no gfx link) | `PoseSync` |

Umbrella include: `vertexnova/robot/robot.h`.

## Control-loop data flow

```text
Observation ◄── backend.observation()
       │
       ▼
   IPolicy::predict ──► Action
       │
       ▼
   IRobotBackend::step(action, dt)
       │
       ├──► JointState
       ├──► LinkPoseArray ──► PoseSync ──► app / vnegfx entities
       └──► time
```

Typical app tick:

1. `obs = backend.observation()`
2. `action = policy.predict(obs)` (or teleop / replay)
3. `backend.step(action, dt)`
4. `PoseSync::copyWorldMatrices(backend.linkPoses(), worlds)`
5. App applies `worlds[i]` to gfx entities

## Backend strategy

`IRobotBackend` is the seam for all “where does the robot live?” answers:

| Backend | Role | Status |
|---------|------|--------|
| `KinematicBackend` | FK-only; joint targets update poses; no contacts | **Implemented** |
| `RealRobotBackendStub` | Future hardware bus (e.g. SO-ARM class) | Stub (throws) |
| `ExternalSimBackendStub` | Future Isaac / process IPC | Stub (throws) |
| Future `vnesim` adapter | In-process PhysX / ovphysx | Planned (separate repo) |

Core never links PhysX, Isaac, or PyTorch.

## Dependencies

| Dependency | Link | Required |
|------------|------|----------|
| `vnemath` (`vne::math`) | Public — poses, transforms | **Yes** |
| `vnecommon` / `vnelogging` | Optional public when present | Standard VNE |
| `vnegfx` / `vnescene` / `vnewindow` | **Examples / apps only** | No |
| googletest | Tests | Dev |

CMake options follow VertexNova: `VNE_ROBOT_*`, target `vnerobot`, alias `vne::robot`.

## FK model (current)

Joints are processed in topological order:

```text
T_world_child = T_world_parent * joint.origin * joint_motion(q)
```

- **Revolute:** `rotate(q, axis)`
- **Prismatic:** `translate(axis * q)`
- **Fixed:** identity motion

Actuated DOFs are non-fixed joints in array order. Hand-authored models first (`makePlanar2Link`, `makeSerial6Dof`); URDF comes later.

## Dataset bridge

Episodes use a minimal JSON schema (see [lerobot_dataset_mapping.md](lerobot_dataset_mapping.md)). C++ does not speak to the Hub yet. Intended path:

1. Python exports LeRobot episode → JSON (+ images)
2. `Episode::loadJsonFile` + `EpisodePlayer` → `KinematicBackend`
3. Trained weights → `IPolicy` implementation

## Boundaries (do not blur)

| Put in vnerobot | Put elsewhere |
|-----------------|---------------|
| Joint/link graph, FK/IK | Triangle meshes, materials (`vnegfx`) |
| Action/observation schema | Camera GPU upload (`vnegfx` / `vnerhi`) |
| Soft joint limits | Contact, friction, soft bodies (`vnesim` / Isaac) |
| Policy `predict()` | Training loops (LeRobot) |
| PoseSync matrices | Windowing / input (`vnewindow` / `vneinteraction`) |

## Examples (living architecture checks)

| Example | Exercises |
|---------|-----------|
| `01_hello_robot` | Library link, model smoke |
| `02_fk_viewer` | Backend + PoseSync (console stand-in for gfx) |
| `03_episode_replay` | Episode + player + stub policy |

## Related docs

- [VISION.md](VISION.md)
- [ROADMAP.md](ROADMAP.md)
- [robot.md](robot.md)
