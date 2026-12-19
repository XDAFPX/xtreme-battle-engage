#include "Anm2Player.h"
#include <cmath>

namespace Anm2 {

Player::Player()
    : m_actor(nullptr)
    , m_currentAnim(nullptr)
    , m_time(0.0f)
    , m_speed(1.0f)
    , m_isPlaying(false)
    , m_isFinished(false)
    , m_loopOverride(true)
    , m_useLoopOverride(false)
{
}

Player::Player(const AnimatedActor* actor)
    : Player()
{
    setActor(actor);
}

void Player::setActor(const AnimatedActor* actor) {
    m_actor = actor;
    m_currentAnim = nullptr;
    m_currentAnimName.clear();
    m_time = 0.0f;
    m_isPlaying = false;
    m_isFinished = false;

    if (m_actor && !m_actor->defaultAnimation.empty()) {
        play(m_actor->defaultAnimation);
    }
}

bool Player::play(const std::string& animName, bool forceRestart) {
    if (!m_actor) return false;

    const Animation* anim = m_actor->findAnimation(animName);
    if (!anim) {
        if (!m_actor->animations.empty()) {
            anim = &m_actor->animations.front();
        } else {
            return false;
        }
    }

    if (!forceRestart && m_currentAnim == anim && m_isPlaying) {
        return true;
    }

    m_currentAnim = anim;
    m_currentAnimName = anim->name;
    m_time = 0.0f;
    m_isPlaying = true;
    m_isFinished = false;
    m_firedTriggers.clear();

    checkTriggers(-1, 0);

    return true;
}

void Player::stop() {
    m_isPlaying = false;
    m_isFinished = true;
    m_time = 0.0f;
}

void Player::pause() {
    m_isPlaying = false;
}

void Player::resume() {
    if (m_currentAnim) {
        m_isPlaying = true;
    }
}

int Player::getTotalFrameCount() const {
    if (!m_currentAnim) return 0;
    return m_currentAnim->calculateTotalDuration();
}

void Player::update(float deltaSeconds) {
    if (!m_isPlaying || !m_currentAnim || !m_actor) return;

    float fps = m_actor->info.fps > 0.0f ? m_actor->info.fps : 30.0f;
    float frameIncrement = deltaSeconds * fps * m_speed;

    int prevFrame = static_cast<int>(m_time);
    m_time += frameIncrement;
    int totalDur = getTotalFrameCount();

    bool loop = m_useLoopOverride ? m_loopOverride : m_currentAnim->loop;

    if (totalDur > 0) {
        if (m_time >= static_cast<float>(totalDur)) {
            if (loop) {
                while (m_time >= static_cast<float>(totalDur)) {
                    m_time -= static_cast<float>(totalDur);
                }
                int currFrame = static_cast<int>(m_time);
                checkTriggers(prevFrame, totalDur - 1);
                checkTriggers(-1, currFrame);
            } else {
                m_time = static_cast<float>(totalDur - 1);
                m_isPlaying = false;
                m_isFinished = true;
                checkTriggers(prevFrame, totalDur - 1);
            }
        } else {
            int currFrame = static_cast<int>(m_time);
            if (currFrame != prevFrame) {
                checkTriggers(prevFrame, currFrame);
            }
        }
    }
}

void Player::tick(int ticks) {
    if (!m_isPlaying || !m_currentAnim) return;

    int prevFrame = static_cast<int>(m_time);
    m_time += static_cast<float>(ticks) * m_speed;
    int totalDur = getTotalFrameCount();

    bool loop = m_useLoopOverride ? m_loopOverride : m_currentAnim->loop;

    if (totalDur > 0) {
        if (m_time >= static_cast<float>(totalDur)) {
            if (loop) {
                while (m_time >= static_cast<float>(totalDur)) {
                    m_time -= static_cast<float>(totalDur);
                }
                int currFrame = static_cast<int>(m_time);
                checkTriggers(prevFrame, totalDur - 1);
                checkTriggers(-1, currFrame);
            } else {
                m_time = static_cast<float>(totalDur - 1);
                m_isPlaying = false;
                m_isFinished = true;
                checkTriggers(prevFrame, totalDur - 1);
            }
        } else {
            int currFrame = static_cast<int>(m_time);
            if (currFrame != prevFrame) {
                checkTriggers(prevFrame, currFrame);
            }
        }
    }
}

void Player::checkTriggers(int prevFrame, int currentFrame) {
    if (!m_currentAnim || !m_actor) return;

    for (const auto& trig : m_currentAnim->triggers) {
        if (trig.frame > prevFrame && trig.frame <= currentFrame) {
            Trigger fired = trig;
            const Event* ev = m_actor->findEvent(trig.eventId);
            if (ev) {
                fired.eventName = ev->name;
            }
            m_firedTriggers.push_back(fired);
            if (m_triggerCallback) {
                m_triggerCallback(fired);
            }
        }
    }
}

Frame Player::getEvaluatedRootFrame() const {
    if (!m_currentAnim) return Frame{};
    return m_currentAnim->rootAnimation.getFrameAtTime(static_cast<int>(m_time));
}

bool Player::getEvaluatedLayerFrame(int layerId, Frame& outFrame) const {
    if (!m_currentAnim) return false;

    for (const auto& la : m_currentAnim->layerAnimations) {
        if (la.layerId == layerId && la.visible) {
            outFrame = la.getFrameAtTime(static_cast<int>(m_time));
            return true;
        }
    }
    return false;
}

} // namespace Anm2
