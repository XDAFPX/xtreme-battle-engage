#pragma once

#include <array>

#include "Gfx.h"
#include "Splashscreen.h"

enum GfxObjects
{
    soul
};

enum GameState
{
    splashscreenShown = 0,
    boss_battle = 1,
    dialogue = 2,
    own_splash = 3,
};

struct Soul
{
    uint32_t screen;
    uint32_t moudle;
    float x;
    float y;
    float radius;
};

static const int kMaxBullets = 1024;

struct BulletBuffer
{
    std::array<float, kMaxBullets> x;
    std::array<float, kMaxBullets> y;
    std::array<float, kMaxBullets> vx;
    std::array<float, kMaxBullets> vy;
    std::array<float, kMaxBullets> radius;
    int count;
};

class XTREME_BATTLE____ENGAGE : public Cubios::Application
{
public:
    XTREME_BATTLE____ENGAGE();
    virtual ~XTREME_BATTLE____ENGAGE();

    virtual void on_PhysicsTick(const std::array<Cubios::Screen, 3> &screens) override;
    virtual void on_Twist(const Cubios::TOPOLOGY_twistInfo_t &twist) override;
    virtual void on_Message(uint32_t type, uint8_t *pkt, u32_t size) override;
    virtual void on_ExternalMessage(uint8_t *pkt, u32_t size) override;
    virtual void on_Pat(uint32_t count) override;
    virtual void on_Render(std::array<Cubios::Screen, 3> &screens) override;
    virtual void on_Tick(uint32_t currentTime, uint32_t deltaTime) override;
    virtual void on_Timer(uint8_t timerID) override;
    virtual void on_Close() override;

    void InitializeResources();

    void draw_game_screen_1(Cubios::Screen *it);
    void draw_background();
    void draw_soul(Cubios::Screen *it);
    void draw_bullets(int slot, int angle);
    void draw_debug_axes(int slot, int angle);
    void draw_debug_twist(int id);

    void refresh_topology();
    void move_soul(const Cubios::TOPOLOGY_twistInfo_t &twist);

    void spawn_bullet(float x, float y, float vx, float vy, float radius);
    void remove_bullet(int index);
    void update_bullets(uint32_t deltaTime);
    void check_soul_hits(uint32_t currentTime);

private:
    Cubios::Splashscreen *splashScreen;
    GameState gameState;
    Soul soul;
    BulletBuffer bullets;
    std::array<int, 3> screenSlot;
    std::array<int, 3> screenAngle;
    bool started;
    int hits;
    uint32_t invulnUntil;
};