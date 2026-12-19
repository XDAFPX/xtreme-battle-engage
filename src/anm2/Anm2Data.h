#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <algorithm>

namespace Anm2 {

struct Info {
    std::string createdBy = "robot";
    std::string createdOn;
    float fps = 30.0f;
    int version = 104;
};

struct Spritesheet {
    int id = 0;
    std::string path;
    int32_t assetId = -1;
};

struct Layer {
    int id = 0;
    std::string name;
    int spritesheetId = 0;
};

struct Null {
    int id = 0;
    std::string name;
};

struct Event {
    int id = 0;
    std::string name;
};

struct Frame {
    float xPosition = 0.0f;
    float yPosition = 0.0f;
    float xPivot = 0.0f;
    float yPivot = 0.0f;
    int xCrop = 0;
    int yCrop = 0;
    int width = 0;
    int height = 0;
    float xScale = 100.0f;
    float yScale = 100.0f;
    int delay = 1;
    bool visible = true;
    uint8_t redTint = 255;
    uint8_t greenTint = 255;
    uint8_t blueTint = 255;
    uint8_t alphaTint = 255;
    int16_t redOffset = 0;
    int16_t greenOffset = 0;
    int16_t blueOffset = 0;
    float rotation = 0.0f;
    bool interpolated = false;

    // Linear interpolation helper
    static Frame interpolate(const Frame& a, const Frame& b, float t) {
        if (t <= 0.0f) return a;
        if (t >= 1.0f) return b;

        Frame result = a;
        result.xPosition = a.xPosition + (b.xPosition - a.xPosition) * t;
        result.yPosition = a.yPosition + (b.yPosition - a.yPosition) * t;
        result.xPivot = a.xPivot + (b.xPivot - a.xPivot) * t;
        result.yPivot = a.yPivot + (b.yPivot - a.yPivot) * t;
        result.xScale = a.xScale + (b.xScale - a.xScale) * t;
        result.yScale = a.yScale + (b.yScale - a.yScale) * t;
        result.rotation = a.rotation + (b.rotation - a.rotation) * t;
        
        result.redTint = static_cast<uint8_t>(a.redTint + (b.redTint - a.redTint) * t);
        result.greenTint = static_cast<uint8_t>(a.greenTint + (b.greenTint - a.greenTint) * t);
        result.blueTint = static_cast<uint8_t>(a.blueTint + (b.blueTint - a.blueTint) * t);
        result.alphaTint = static_cast<uint8_t>(a.alphaTint + (b.alphaTint - a.alphaTint) * t);

        result.redOffset = static_cast<int16_t>(a.redOffset + (b.redOffset - a.redOffset) * t);
        result.greenOffset = static_cast<int16_t>(a.greenOffset + (b.greenOffset - a.greenOffset) * t);
        result.blueOffset = static_cast<int16_t>(a.blueOffset + (b.blueOffset - a.blueOffset) * t);

        return result;
    }
};

struct LayerAnimation {
    int layerId = 0;
    bool visible = true;
    std::vector<Frame> frames;

    int getTotalDuration() const {
        int total = 0;
        for (const auto& f : frames) {
            total += (f.delay > 0 ? f.delay : 1);
        }
        return total;
    }

    // Resolves evaluated frame at timeline frame index t
    Frame getFrameAtTime(int frameTime) const {
        if (frames.empty()) return Frame{};
        if (frames.size() == 1 || frameTime <= 0) return frames.front();

        int accumulated = 0;
        for (size_t i = 0; i < frames.size(); ++i) {
            int d = frames[i].delay > 0 ? frames[i].delay : 1;
            if (frameTime < accumulated + d) {
                if (frames[i].interpolated && i + 1 < frames.size()) {
                    float t = static_cast<float>(frameTime - accumulated) / static_cast<float>(d);
                    return Frame::interpolate(frames[i], frames[i + 1], t);
                }
                return frames[i];
            }
            accumulated += d;
        }
        return frames.back();
    }
};

struct RootAnimation {
    std::vector<Frame> frames;

    int getTotalDuration() const {
        int total = 0;
        for (const auto& f : frames) {
            total += (f.delay > 0 ? f.delay : 1);
        }
        return total;
    }

    Frame getFrameAtTime(int frameTime) const {
        if (frames.empty()) return Frame{};
        if (frames.size() == 1 || frameTime <= 0) return frames.front();

        int accumulated = 0;
        for (size_t i = 0; i < frames.size(); ++i) {
            int d = frames[i].delay > 0 ? frames[i].delay : 1;
            if (frameTime < accumulated + d) {
                if (frames[i].interpolated && i + 1 < frames.size()) {
                    float t = static_cast<float>(frameTime - accumulated) / static_cast<float>(d);
                    return Frame::interpolate(frames[i], frames[i + 1], t);
                }
                return frames[i];
            }
            accumulated += d;
        }
        return frames.back();
    }
};

struct Trigger {
    int eventId = 0;
    int frame = 0;
    std::string eventName;
};

struct Animation {
    std::string name = "Idle";
    int frameNum = 1;
    bool loop = true;
    RootAnimation rootAnimation;
    std::vector<LayerAnimation> layerAnimations;
    std::vector<Trigger> triggers;

    int calculateTotalDuration() const {
        int duration = frameNum;
        int rootDur = rootAnimation.getTotalDuration();
        if (rootDur > duration) duration = rootDur;
        for (const auto& la : layerAnimations) {
            int laDur = la.getTotalDuration();
            if (laDur > duration) duration = laDur;
        }
        return duration > 0 ? duration : 1;
    }
};

struct AnimatedActor {
    Info info;
    std::vector<Spritesheet> spritesheets;
    std::vector<Layer> layers;
    std::vector<Null> nulls;
    std::vector<Event> events;
    std::string defaultAnimation = "Idle";
    std::vector<Animation> animations;

    const Animation* findAnimation(const std::string& animName) const {
        for (const auto& anim : animations) {
            if (anim.name == animName) {
                return &anim;
            }
        }
        if (!animations.empty()) {
            return &animations.front();
        }
        return nullptr;
    }

    const Layer* findLayer(int layerId) const {
        for (const auto& l : layers) {
            if (l.id == layerId) return &l;
        }
        return nullptr;
    }

    const Spritesheet* findSpritesheet(int sheetId) const {
        for (const auto& s : spritesheets) {
            if (s.id == sheetId) return &s;
        }
        return nullptr;
    }

    const Event* findEvent(int eventId) const {
        for (const auto& e : events) {
            if (e.id == eventId) return &e;
        }
        return nullptr;
    }
};

} // namespace Anm2
