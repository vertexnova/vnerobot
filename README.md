<p align="center">
  <img src="icons/vertexnova_logo_medallion_with_text.svg" alt="VertexNova Robot" width="320"/>
</p>

<p align="center">
  <strong>VertexNova robotics domain library (vnerobot) — C++20, CMake, tests, examples</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-20-blue.svg" alt="C++ Standard"/>
  <img src="https://img.shields.io/badge/license-Apache%202.0-green.svg" alt="License"/>
</p>

---

# vnerobot

CMake-based C++ library for the [VertexNova](https://github.com/vertexnova) stack: robot models, forward kinematics, control/observation types, kinematic backends, episode replay (LeRobot-shaped), and policy inference hooks.

| Layer | Name |
|-------|------|
| CMake project | `vnerobot` |
| Library target | `vnerobot` / `vne::robot` |
| Headers | `include/vertexnova/robot/` |

## Documentation

| Doc | Description |
|-----|-------------|
| [Vision](docs/vertexnova/robot/VISION.md) | North star and success criteria |
| [Architecture](docs/vertexnova/robot/ARCHITECTURE.md) | Modules, control loop, boundaries |
| [Roadmap](docs/vertexnova/robot/ROADMAP.md) | Done / next / later |
| [API quick start](docs/vertexnova/robot/robot.md) | Headers and minimal usage |
| [LeRobot mapping](docs/vertexnova/robot/lerobot_dataset_mapping.md) | Dataset field bridge |
| [Docs index](docs/vertexnova/robot/README.md) | All robot docs |

## What belongs here

- Kinematic `RobotModel`, FK, joint limits
- `Action` / `Observation` / `JointState` (Physical AI glue)
- `IRobotBackend` + `KinematicBackend` (FK-only sim)
- Episode JSON replay + LeRobot field mapping docs
- `IPolicy` stubs (training stays in Python / LeRobot)
- `viz::PoseSync` helpers for caller-owned gfx transforms

## What does **not** belong here

| Concern | Library |
|---------|---------|
| Mesh / volume / slice rendering | `vnegfx` |
| Metal / Vulkan / WebGPU | `vnerhi` |
| Cameras / lights | `vnescene` |
| Physics (PhysX / Isaac) | future `vnesim` or external process |

## Directory layout

| Path | Description |
|------|-------------|
| `cmake/vnecmake/` | CMake modules submodule |
| `configs/` | Generated `config.h` |
| `deps/external/` | googletest |
| `deps/internal/` | vnecommon, vnelogging, vnemath |
| `include/vertexnova/robot/` | Public API |
| `src/` | Implementation |
| `tests/` | Google Test suite |
| `examples/` | hello, FK viewer, episode replay |
| `testdata/` | Episode JSON fixtures |
| `docs/vertexnova/robot/` | Design notes |

## Prerequisites

- **CMake** 3.19+
- **C++20** compiler
- Submodules (or sibling checkouts of `vnemath`, `vnecommon`, `vnelogging`, `vnecmake`)

```bash
git submodule update --init --recursive
```

## Build

```bash
# Shared (default), tests + examples (DEV default when top-level)
cmake -B build/shared -DCMAKE_BUILD_TYPE=Debug -DVNE_ROBOT_DEV=ON
cmake --build build/shared -j8
ctest --test-dir build/shared --output-on-failure
```

Or:

```bash
./scripts/build_macos.sh -t Debug -a configure_and_build
./scripts/build_macos.sh -t Debug -a test
```

Options: `VNE_ROBOT_LIB_TYPE` (`shared`|`static`), `VNE_ROBOT_TESTS`, `VNE_ROBOT_EXAMPLES`, `VNE_ROBOT_CI`.

## Learning (parallel)

- [Hugging Face Robotics Course](https://huggingface.co/learn/robotics-course/en/unit0/1)
- [LeRobot docs](https://huggingface.co/docs/lerobot/en/index)
- [Modern Robotics](https://www.coursera.org/specializations/modernrobotics) (Courses 1–2 for FK/IK)

## License

Apache 2.0 — see [LICENSE](LICENSE).
