#pragma once

#include <array>

#include "BulletStore.h"
#include "Gfx.h"
#include "ScreenMap.h"
#include "Soul.h"
#include "Splashscreen.h"
#include "fighter/FighterGameState.h"

enum GfxObjects {
    soul
};

enum GameState {
    splashscreenShown = 0,
    boss_battle = 1,
    dialogue = 2,
    own_splash = 3,
    fighter_battle = 4,
    character_select = 5,
};

class XTREME_BATTLE____ENGAGE : public Cubios::Application {
   public:
    XTREME_BATTLE____ENGAGE();
    virtual ~XTREME_BATTLE____ENGAGE();

    virtual void on_PhysicsTick(const std::array<Cubios::Screen, 3>& screens) override;
    virtual void on_Twist(const Cubios::TOPOLOGY_twistInfo_t& twist) override;
    virtual void on_Message(uint32_t type, uint8_t* pkt, u32_t size) override;
    virtual void on_ExternalMessage(uint8_t* pkt, u32_t size) override;
    virtual void on_Pat(uint32_t count) override;
    virtual void on_Render(std::array<Cubios::Screen, 3>& screens) override;
    virtual void on_Tick(uint32_t currentTime, uint32_t deltaTime) override;
    void on_Start();
    virtual void on_Timer(uint8_t timerID) override;
    virtual void on_Close() override;

    void InitializeResources();

    Fighter::FighterGameState& getFighterGame() { return fighterGame; }

   private:
    void init_splashscreen();
    void spawn_test_bullets();
    void resolve_soul_hit(uint32_t currentTime);
    void draw_game_screen(Cubios::Screen* it);
    void draw_soul(Cubios::Screen* it);

    Cubios::Splashscreen* splashScreen;
    GameState gameState;
    ScreenMap screenMap;
    Game::BulletStore bullets;
    Soul soul;
    Fighter::FighterGameState fighterGame;
    bool started;
    int fileTestMask;
    int fileTestError;
};