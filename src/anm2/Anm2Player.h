#pragma once

#include "Anm2Data.h"
#include <string>
#include <vector>
#include <functional>

namespace Anm2 {

class Player {
public:
    Player();
    explicit Player(const AnimatedActor* actor);

    void setActor(const AnimatedActor* actor);
    const AnimatedActor* getActor() const { return m_actor; }

    bool play(const std::string& animName, bool forceRestart = false);
    void stop();
    void pause();
    void resume();

    void setSpeed(float speed) { m_speed = speed > 0.0f ? speed : 1.0f; }
    float getSpeed() const { return m_speed; }

    void setLoop(bool loop) { m_loopOverride = loop; m_useLoopOverride = true; }
    void clearLoopOverride() { m_useLoopOverride = false; }

    // Advances timeline by delta time in seconds
    void update(float deltaSeconds);

    // Advances timeline by integer frame ticks
    void tick(int ticks = 1);

    // Timeline position
    int getCurrentFrameTime() const { return static_cast<int>(m_time); }
    int getTotalFrameCount() const;

    bool isPlaying() const { return m_isPlaying; }
    bool isFinished() const { return m_isFinished; }
    const std::string& getCurrentAnimationName() const { return m_currentAnimName; }
    const Animation* getCurrentAnimation() const { return m_currentAnim; }

    // Transform evaluation
    Frame getEvaluatedRootFrame() const;
    bool getEvaluatedLayerFrame(int layerId, Frame& outFrame) const;

    // Triggers fired in latest update/tick
    const std::vector<Trigger>& getFiredTriggers() const { return m_firedTriggers; }
    void clearFiredTriggers() { m_firedTriggers.clear(); }

    using TriggerCallback = std::function<void(const Trigger&)>;
    void setTriggerCallback(TriggerCallback cb) { m_triggerCallback = cb; }

private:
    const AnimatedActor* m_actor = nullptr;
    const Animation* m_currentAnim = nullptr;
    std::string m_currentAnimName;

    float m_time = 0.0f;
    float m_speed = 1.0f;
    bool m_isPlaying = false;
    bool m_isFinished = false;
    bool m_loopOverride = true;
    bool m_useLoopOverride = false;

    std::vector<Trigger> m_firedTriggers;
    TriggerCallback m_triggerCallback;

    void checkTriggers(int prevFrame, int currentFrame);
};

} // namespace Anm2
