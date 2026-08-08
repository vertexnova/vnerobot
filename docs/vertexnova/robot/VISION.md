# Vision

## One-liner

**`vnerobot` is the robotics and Physical AI runtime glue for VertexNova** — so apps built on `vnemath` / `vnegfx` / `vnerhi` can host robots, replay demonstrations, and run learned policies, without owning training or physics engines.

## North star

Enable this loop end-to-end in a VertexNova product:

```text
Teleoperate / demonstrate
        → record episodes (LeRobot-shaped)
        → train policies (Python / LeRobot / Isaac Lab)
        → deploy inference into vnerobot
        → visualize and interact via vnegfx (Metal / Vulkan / WebGPU)
```

Training and large-scale simulation stay in the broader ecosystem (Hugging Face LeRobot, Isaac, PhysX). VertexNova owns **native runtime, viz, and product UX**.

## Why this library exists

VertexNova already has a strong graphics stack. Robotics needs a separate domain layer:

| Need | Owner |
|------|--------|
| Link/joint model, FK/IK, joint limits | **vnerobot** |
| Sense → act types (`Observation`, `Action`) | **vnerobot** |
| Dataset replay / policy inference hooks | **vnerobot** |
| Mesh, volume, slice, OIT rendering | vnegfx |
| GPU backends | vnerhi |
| Cameras / lights | vnescene |
| Contact physics / parallel envs | future vnesim, Isaac, PhysX (external) |
| Policy *training* | Python / LeRobot |

Without `vnerobot`, every app would reinvent kinematic trees and obs/action wiring. With it, apps share one robotics API and plug viz or hardware underneath.

## Principles

1. **Domain over engines** — model, control, and I/O first; PhysX/Isaac are backends, not the core.
2. **Train elsewhere, run here** — `IPolicy` is inference-only; no SGD in C++.
3. **Thin viz bridge** — `viz::PoseSync` hands world matrices to the caller; no hard `vnegfx` dependency in core.
4. **LeRobot-aligned types** — state/action/images/timestamps map cleanly to Hub datasets for a future bridge.
5. **Learn by doing** — examples and fixtures stay small and runnable on macOS without NVIDIA hardware.

## Success criteria (product-level)

You have succeeded when a VertexNova app can:

1. Load or build a robot model and show it moving (FK → gfx).
2. Replay a recorded demonstration episode in that viewer.
3. Run a trained policy (ONNX or sidecar) against a backend (kinematic, sim, or real).
4. Keep rendering, XR, and medical/volume viz on the existing engine without forking robotics into a separate stack.

## Non-goals

- Replacing Isaac Sim or MuJoCo as a research training platform
- Shipping a full URDF/ROS stack on day one
- Embedding PyTorch or Hugging Face Hub clients in core C++
- Owning RTX/Omniverse as the primary renderer (VertexNova keeps `vnerhi` / `vnegfx`)

## Related docs

- [ARCHITECTURE.md](ARCHITECTURE.md) — how the pieces fit
- [ROADMAP.md](ROADMAP.md) — what ships when
- [robot.md](robot.md) — API quick start
- [lerobot_dataset_mapping.md](lerobot_dataset_mapping.md) — dataset field bridge
