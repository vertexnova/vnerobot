# Roadmap

Statuses: **Done** · **Next** · **Later** · **Out of scope (here)**

## Done (v0.1 foundation)

Matches the original library plan Phases 0–5 at stub/skeleton quality:

- [x] Scaffold from vnetemplate → `vne::robot` / `VNE_ROBOT_*`
- [x] `RobotModel` + planar 2-link / serial 6-DoF helpers
- [x] `ForwardKinematics` + unit tests
- [x] `JointState`, `Action`, `Observation`
- [x] `JointLimitHelper` + `KinematicBackend`
- [x] `viz::PoseSync` + `02_fk_viewer` (console; gfx-ready matrices)
- [x] Episode JSON load/replay + LeRobot mapping doc
- [x] `IPolicy` / stubs + real/sim backend stubs
- [x] Vision / architecture / roadmap docs

## Next (near-term product usefulness)

Ordered for learn-by-doing and demo value:

1. **URDF (or simplified) loader** → `RobotModel`  
   Real arms without hand-authoring every joint.

2. **True gfx FK viewer**  
   Example that depends on `vnegfx` (+ `vnescene`) and draws link frames/meshes from `PoseSync`. Keep core free of gfx.

3. **Numeric IK** (at least for planar / simple serial chains)  
   Click-to-reach style demos; pairs with Modern Robotics Course 2.

4. **LeRobot export bridge (Python script in-repo or sibling)**  
   Hub dataset / local LeRobot episode → our JSON (+ image paths).

5. **Richer teleop mapping**  
   Keyboard/gamepad → `Action` (may use `vneinteraction` in examples).

## Later (Physical AI deploy path)

6. **ONNX (or TorchScript) `IPolicy` implementation**  
   Replace `OnnxPolicyStub` with a real runtime; keep training in LeRobot.

7. **Camera observation path**  
   Fill `Observation::images` from files or capture; document GPU upload via gfx.

8. **`vnesim` sibling + PhysX/ovphysx adapter**  
   Implement `IRobotBackend` with contacts; still optional on macOS (kinematic fallback).

9. **External Isaac backend**  
   Process/IPC or shared protocol behind `ExternalSimBackendStub` — train in Isaac Lab, visualize in VertexNova.

10. **Real robot backend**  
    SO-ARM / LeRobot-class hardware behind `RealRobotBackendStub`.

11. **Jacobians, dynamics helpers**  
    As needed for control and teaching — not a full MuJoCo replacement.

## Out of scope for this repo

| Item | Where it lives |
|------|----------------|
| Policy training, Hub upload | LeRobot / Python |
| Full Isaac Sim application | NVIDIA Isaac |
| Core rendering / RHI | vnegfx / vnerhi |
| Omniverse as required runtime | Not required |

## Learning track (parallel to engineering)

Keep building skills while shipping the “Next” list:

| Focus | Resource | Feeds |
|-------|----------|--------|
| Physical AI loop | [HF Robotics Course](https://huggingface.co/learn/robotics-course/en/unit0/1) + [LeRobot](https://huggingface.co/docs/lerobot) | Dataset, policy |
| SE(3) / FK / IK | [Modern Robotics](https://www.coursera.org/specializations/modernrobotics) Courses 1–2 | Model, kinematics |
| Sim / scale | Isaac docs when you have Linux + NVIDIA | External backend |

Suggested mix: ~60% LeRobot hands-on, ~40% classical kinematics implemented back into this library.

## Versioning intent

| Version | Meaning |
|---------|---------|
| **0.1.x** | Kinematic core + replay + hooks (current) |
| **0.2.x** | URDF + gfx example + IK MVP |
| **0.3.x** | LeRobot bridge + real ONNX policy path |
| **1.0** | Stable API for model/backend/policy used by a shipping VertexNova app |

Exact SemVer may adjust; treat 0.x as evolving API.

## Related docs

- [VISION.md](VISION.md)
- [ARCHITECTURE.md](ARCHITECTURE.md)
- [robot.md](robot.md)
