# Changelog

## [0.1.0] — 2026-08-08

### Added

- Initial `vne::robot` library scaffolded from vnetemplate
- `RobotModel` (planar 2-link, serial 6-DoF helpers) + forward kinematics
- `JointState`, `Action`, `Observation`, joint limit helpers
- `KinematicBackend` and external/real backend stubs
- Episode JSON load/replay + LeRobot dataset mapping docs
- `IPolicy` / `StubPolicy` / `OnnxPolicyStub`
- `viz::PoseSync` for caller-owned transform sync
- Examples: hello, FK viewer, episode replay
