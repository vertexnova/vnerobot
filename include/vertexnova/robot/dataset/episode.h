#pragma once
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

#include "vertexnova/robot/export.h"
#include "vertexnova/robot/state/observation.h"

#include <string>
#include <vector>

namespace vne {
namespace robot {

class IRobotBackend;

/** @brief One synchronized frame in an episode (LeRobot-shaped). */
struct EpisodeFrame {
    JointState state;
    Action action;
    double timestamp_s = 0.0;
    std::vector<std::string> image_paths;  // optional per-camera paths
};

/**
 * @brief Recorded demonstration episode for replay and training export.
 *
 * See docs/vertexnova/robot/lerobot_dataset_mapping.md for Hub field mapping.
 */
class VNE_ROBOT_API Episode {
   public:
    Episode() = default;

    [[nodiscard]] const std::string& id() const noexcept { return id_; }
    void setId(std::string id) { id_ = std::move(id); }

    [[nodiscard]] const std::vector<EpisodeFrame>& frames() const noexcept { return frames_; }
    [[nodiscard]] std::vector<EpisodeFrame>& frames() noexcept { return frames_; }

    void clear() { frames_.clear(); }
    void addFrame(EpisodeFrame frame);
    [[nodiscard]] std::size_t size() const noexcept { return frames_.size(); }
    [[nodiscard]] bool empty() const noexcept { return frames_.empty(); }

    /**
     * @brief Load a minimal JSON episode fixture.
     *
     * Format:
     * {
     *   "id": "...",
     *   "frames": [
     *     {"t": 0.0, "state": [0,0], "action": [0,0], "images": ["a.png"]}
     *   ]
     * }
     */
    [[nodiscard]] static bool loadJsonFile(const std::string& path, Episode& out, std::string* error = nullptr);

    /** @brief Parse JSON text (same schema as loadJsonFile). */
    [[nodiscard]] static bool loadJsonString(const std::string& json, Episode& out, std::string* error = nullptr);

   private:
    std::string id_;
    std::vector<EpisodeFrame> frames_;
};

/**
 * @brief Replay an Episode through an IRobotBackend (position actions).
 */
class VNE_ROBOT_API EpisodePlayer {
   public:
    explicit EpisodePlayer(const Episode& episode);

    void reset();
    [[nodiscard]] bool finished() const noexcept;
    [[nodiscard]] std::size_t index() const noexcept { return index_; }

    /**
     * @brief Apply the current frame's action and advance.
     * @return false if already finished.
     */
    bool step(IRobotBackend& backend, float default_dt_s = 0.05f);

    [[nodiscard]] const EpisodeFrame* current() const noexcept;

   private:
    const Episode* episode_ = nullptr;
    std::size_t index_ = 0;
};

}  // namespace robot
}  // namespace vne
