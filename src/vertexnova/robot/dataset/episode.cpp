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

#include "vertexnova/robot/dataset/episode.h"
#include "vertexnova/robot/backend/irobot_backend.h"

#include <cctype>
#include <fstream>
#include <sstream>

namespace vne {
namespace robot {
namespace {

class JsonCursor {
   public:
    explicit JsonCursor(const std::string& s) : s_(s) {}

    void skipWs() {
        while (pos_ < s_.size() && std::isspace(static_cast<unsigned char>(s_[pos_]))) {
            ++pos_;
        }
    }

    bool match(char c) {
        skipWs();
        if (pos_ < s_.size() && s_[pos_] == c) {
            ++pos_;
            return true;
        }
        return false;
    }

    bool expect(char c, std::string* error, const char* ctx) {
        if (!match(c)) {
            if (error) {
                *error = std::string("expected '") + c + "' " + ctx;
            }
            return false;
        }
        return true;
    }

    bool parseString(std::string& out, std::string* error) {
        skipWs();
        if (pos_ >= s_.size() || s_[pos_] != '"') {
            if (error) {
                *error = "expected string";
            }
            return false;
        }
        ++pos_;
        out.clear();
        while (pos_ < s_.size() && s_[pos_] != '"') {
            if (s_[pos_] == '\\' && pos_ + 1 < s_.size()) {
                ++pos_;
            }
            out.push_back(s_[pos_++]);
        }
        if (pos_ >= s_.size() || s_[pos_] != '"') {
            if (error) {
                *error = "unterminated string";
            }
            return false;
        }
        ++pos_;
        return true;
    }

    bool parseNumber(double& out, std::string* error) {
        skipWs();
        const std::size_t start = pos_;
        if (pos_ < s_.size() && (s_[pos_] == '-' || s_[pos_] == '+')) {
            ++pos_;
        }
        while (pos_ < s_.size() && (std::isdigit(static_cast<unsigned char>(s_[pos_])) || s_[pos_] == '.' ||
                                    s_[pos_] == 'e' || s_[pos_] == 'E' || s_[pos_] == '+' || s_[pos_] == '-')) {
            // Allow exponent signs only after e/E; keep simple.
            ++pos_;
        }
        if (start == pos_) {
            if (error) {
                *error = "expected number";
            }
            return false;
        }
        try {
            out = std::stod(s_.substr(start, pos_ - start));
        } catch (...) {
            if (error) {
                *error = "invalid number";
            }
            return false;
        }
        return true;
    }

    bool parseFloatArray(std::vector<float>& out, std::string* error) {
        out.clear();
        if (!expect('[', error, "array")) {
            return false;
        }
        skipWs();
        if (match(']')) {
            return true;
        }
        while (true) {
            double v = 0.0;
            if (!parseNumber(v, error)) {
                return false;
            }
            out.push_back(static_cast<float>(v));
            skipWs();
            if (match(']')) {
                return true;
            }
            if (!expect(',', error, "array")) {
                return false;
            }
        }
    }

    bool parseStringArray(std::vector<std::string>& out, std::string* error) {
        out.clear();
        if (!expect('[', error, "string array")) {
            return false;
        }
        skipWs();
        if (match(']')) {
            return true;
        }
        while (true) {
            std::string item;
            if (!parseString(item, error)) {
                return false;
            }
            out.push_back(std::move(item));
            skipWs();
            if (match(']')) {
                return true;
            }
            if (!expect(',', error, "string array")) {
                return false;
            }
        }
    }

   private:
    const std::string& s_;
    std::size_t pos_ = 0;
};

bool parseEpisode(JsonCursor& cur, Episode& out, std::string* error) {
    out.clear();
    if (!cur.expect('{', error, "object")) {
        return false;
    }
    bool first = true;
    while (true) {
        cur.skipWs();
        if (cur.match('}')) {
            break;
        }
        if (!first && !cur.expect(',', error, "object")) {
            return false;
        }
        first = false;

        std::string key;
        if (!cur.parseString(key, error) || !cur.expect(':', error, "key")) {
            return false;
        }

        if (key == "id") {
            std::string id;
            if (!cur.parseString(id, error)) {
                return false;
            }
            out.setId(std::move(id));
        } else if (key == "frames") {
            if (!cur.expect('[', error, "frames")) {
                return false;
            }
            cur.skipWs();
            if (cur.match(']')) {
                continue;
            }
            while (true) {
                EpisodeFrame frame;
                if (!cur.expect('{', error, "frame")) {
                    return false;
                }
                bool ffirst = true;
                while (true) {
                    cur.skipWs();
                    if (cur.match('}')) {
                        break;
                    }
                    if (!ffirst && !cur.expect(',', error, "frame")) {
                        return false;
                    }
                    ffirst = false;
                    std::string fkey;
                    if (!cur.parseString(fkey, error) || !cur.expect(':', error, "frame key")) {
                        return false;
                    }
                    if (fkey == "t" || fkey == "timestamp") {
                        if (!cur.parseNumber(frame.timestamp_s, error)) {
                            return false;
                        }
                    } else if (fkey == "state") {
                        std::vector<float> vals;
                        if (!cur.parseFloatArray(vals, error)) {
                            return false;
                        }
                        frame.state.resize(vals.size());
                        frame.state.positions() = vals;
                    } else if (fkey == "action") {
                        std::vector<float> vals;
                        if (!cur.parseFloatArray(vals, error)) {
                            return false;
                        }
                        frame.action.type = ActionType::JointPosition;
                        frame.action.joint.resize(vals.size());
                        frame.action.joint.positions() = vals;
                    } else if (fkey == "images") {
                        if (!cur.parseStringArray(frame.image_paths, error)) {
                            return false;
                        }
                    } else {
                        if (error) {
                            *error = "unknown frame key: " + fkey;
                        }
                        return false;
                    }
                }
                out.addFrame(std::move(frame));
                cur.skipWs();
                if (cur.match(']')) {
                    break;
                }
                if (!cur.expect(',', error, "frames")) {
                    return false;
                }
            }
        } else {
            if (error) {
                *error = "unknown episode key: " + key;
            }
            return false;
        }
    }
    return true;
}

}  // namespace

void Episode::addFrame(EpisodeFrame frame) {
    frames_.push_back(std::move(frame));
}

bool Episode::loadJsonFile(const std::string& path, Episode& out, std::string* error) {
    std::ifstream in(path);
    if (!in) {
        if (error) {
            *error = "failed to open " + path;
        }
        return false;
    }
    std::ostringstream ss;
    ss << in.rdbuf();
    return loadJsonString(ss.str(), out, error);
}

bool Episode::loadJsonString(const std::string& json, Episode& out, std::string* error) {
    JsonCursor cur(json);
    return parseEpisode(cur, out, error);
}

EpisodePlayer::EpisodePlayer(const Episode& episode) : episode_(&episode) {}

void EpisodePlayer::reset() {
    index_ = 0;
}

bool EpisodePlayer::finished() const noexcept {
    return episode_ == nullptr || index_ >= episode_->size();
}

const EpisodeFrame* EpisodePlayer::current() const noexcept {
    if (finished()) {
        return nullptr;
    }
    return &episode_->frames()[index_];
}

bool EpisodePlayer::step(IRobotBackend& backend, float default_dt_s) {
    if (finished()) {
        return false;
    }
    const EpisodeFrame& frame = episode_->frames()[index_];
    float dt = default_dt_s;
    if (index_ + 1 < episode_->size()) {
        const double next_t = episode_->frames()[index_ + 1].timestamp_s;
        const double cur_t = frame.timestamp_s;
        if (next_t > cur_t) {
            dt = static_cast<float>(next_t - cur_t);
        }
    }
    backend.step(frame.action, dt);
    ++index_;
    return true;
}

}  // namespace robot
}  // namespace vne
