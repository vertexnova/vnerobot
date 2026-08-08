# LeRobotDataset field mapping

This document maps Hugging Face [LeRobotDataset](https://huggingface.co/docs/lerobot) concepts to `vne::robot` types for a future Python bridge. C++ does not talk to the Hub yet; it loads a minimal JSON episode fixture for replay.

## Core correspondence

| LeRobot / Hub | `vne::robot` | Notes |
|---------------|--------------|--------|
| `observation.state` | `Observation::joint` / `EpisodeFrame::state` | Proprioceptive vector (joint positions) |
| `action` | `Action` / `EpisodeFrame::action` | Typically joint targets (`ActionType::JointPosition`) |
| `observation.images.*` | `Observation::images` / `EpisodeFrame::image_paths` | Paths or CPU buffers; GPU upload via vnegfx |
| `timestamp` / frame index | `EpisodeFrame::timestamp_s` | Seconds from episode start |
| episode / video chunk | `Episode` | One demonstration trajectory |

## JSON fixture schema (vnerobot)

```json
{
  "id": "planar_demo",
  "frames": [
    {
      "t": 0.0,
      "state": [0.0, 0.0],
      "action": [0.1, -0.1],
      "images": ["cam_high/frame_000000.png"]
    }
  ]
}
```

Loaded by `Episode::loadJsonFile` / `loadJsonString`. Replay with `EpisodePlayer` + `KinematicBackend`.

## Recommended bridge (later)

1. Python: `LeRobotDataset` → export per-episode JSON (+ optional image dump).
2. C++: `Episode::loadJsonFile` → `EpisodePlayer` → viz / eval.
3. Inference: train in LeRobot; deploy via `IPolicy` (ONNX / sidecar) into `IRobotBackend::step`.

## Non-goals (this phase)

- Full parquet/video LeRobotDataset reader in C++
- Hugging Face Hub client
- Training loops inside `vnerobot`
