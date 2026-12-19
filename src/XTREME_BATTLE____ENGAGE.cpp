#include <stdint.h>
#include <string>
#include <vector>
#include <memory>


#include "AppManager.h"
#include "XTREME_BATTLE____ENGAGE.h"
#include "BulletDrawer.h"
#include "BulletSystems.h"
#include "DebugDrawer.h"
#include "Random.h"

using namespace Cubios;
using namespace Cubios::Math;
using namespace Cubios::Gfx;

static const bool kShowSlotLabels = false;
static const bool kShowAxes = false;
static const bool kShowTwist = false;

void OnInit(Cubios::AppManager &appMgr)
{
    XTREME_BATTLE____ENGAGE *theApp = new XTREME_BATTLE____ENGAGE();

    appMgr.SetApplication(theApp, "QVVRvhew5r");

    theApp->InitializeResources();
}

XTREME_BATTLE____ENGAGE::XTREME_BATTLE____ENGAGE()
{
    this->gameState = GameState::fighter_battle;

    this->splashScreen = new Cubios::Splashscreen(this, Cubios::SplsParms::e_LeadersDataType::typeNumber);
    this->soul = {0, 6, 120.0f, 120.0f, 6.0f, 0, 0};
    this->started = false;
}

XTREME_BATTLE____ENGAGE::~XTREME_BATTLE____ENGAGE()
{
    if (this->splashScreen != nullptr)
        delete this->splashScreen;
}

void XTREME_BATTLE____ENGAGE::InitializeResources()
{
    this->Scene.CreateObjectWithID(GfxObjects::soul, new Sprite("g_soul_1.png", Transform(120, 120, 0)));
    this->Scene[GfxObjects::soul]->Color.SetA(255);

}

void XTREME_BATTLE____ENGAGE::init_splashscreen()
{
    if (this->splashScreen == nullptr)
    {
        return;
    }

    bool show_saved_values = false;

    this->splashScreen->InitSplashScreenSprites(Cubios::GFX_getAssetId("ss_back.png"),
                                                Cubios::GFX_getAssetId("ss_main.png"),
                                                Cubios::GFX_getAssetId("ss_name.png"),
                                                Cubios::GFX_getAssetId("ss_QR_code.png"),
                                                Cubios::GFX_getAssetId("ss_board.png"),
                                                Cubios::GFX_getAssetId("ss_results.png"),
                                                Cubios::GFX_getAssetId("ss_twist_1.png"),
                                                Cubios::GFX_getAssetId("ss_twist_2.png"),
                                                Cubios::GFX_getAssetId("ss_tap.png"));

    this->splashScreen->SetColors(Cubios::Gfx::Colors::orangeRed, Cubios::Gfx::Colors::lightSteelBlue);

    if (!show_saved_values)
    {
        this->splashScreen->SetLeaderBoardTable(Cubios::SplsParms::LeaderBoardWithoutSaves);
    }
    else
    {
        this->splashScreen->SetLeaderBoardTable(Cubios::SplsParms::LeaderBoardWithSaves);

        this->splashScreen->SetNamedValue(0, "time", 1100, Cubios::SplsParms::e_LeadersDataType::typeTime);
        this->splashScreen->SetNamedValue(1, "level", 1, Cubios::SplsParms::e_LeadersDataType::typeNumber);
        this->splashScreen->SetNamedValue(2, "score", 1234, Cubios::SplsParms::e_LeadersDataType::typeNumber);
    }

    this->splashScreen->SetRecord(1234567);
}

void XTREME_BATTLE____ENGAGE::spawn_test_bullets()
{
    // Game::Bullet bullet;

    // bullet.position = {720.0f, 720.0f};
    // bullet.motion = {0.0f, 120.0f};
    // bullet.collider = {40.0f};
    // bullet.look = {0xFFFFFF00};

    // this->bullets.Spawn(bullet);

    Random rng(1234);
    Random burst = rng.Stream(7);

    for (int i = 0; i < 12; ++i)
    {
        float a = burst.AngleDeg() * 0.0174532925f;

        Game::Bullet bullet;
        bullet.position = {720.0f, 720.0f};
        bullet.motion = {cosf(a) * 90.0f, sinf(a) * 90.0f};
        bullet.collider = {10.0f};
        bullet.look = {0xFFFFFF00};

        this->bullets.Spawn(bullet);
    }
}

void XTREME_BATTLE____ENGAGE::resolve_soul_hit(uint32_t currentTime)
{
    if (this->Module != this->soul.module || !this->soul.Vulnerable(currentTime))
    {
        return;
    }

    float sx;
    float sy;

    this->soul.WorldPosition(this->screenMap, sx, sy);

    if (Game::CollisionSystem(this->bullets, sx, sy, this->soul.radius))
    {
        this->soul.Hit(currentTime);
    }
}

void XTREME_BATTLE____ENGAGE::on_Start()
{
    // Initialize scene with default background and spawn fighters
    this->fighterGame.loadScene(Fighter::SceneId::Battle, 1);
}

void XTREME_BATTLE____ENGAGE::on_Tick(uint32_t currentTime, uint32_t deltaTime)
{
    this->screenMap.Refresh(this->Module);

    if (!this->started)
    {
        on_Start();
        this->started = true;
        return;
    }

    this->splashScreen->Tick(currentTime, deltaTime);

    // Update fighter state across all active characters and multiple screens
    this->fighterGame.tick(currentTime, deltaTime, Cubios::TOPOLOGY_twistInfo_t{}, 0);

    Game::MovementSystem(this->bullets, deltaTime);
}

void XTREME_BATTLE____ENGAGE::on_Render(std::array<Cubios::Screen, 3> &screens)
{
    for (auto it = screens.begin(); it != screens.end(); ++it)
    {
        if (this->gameState == GameState::splashscreenShown)
        {
            this->splashScreen->Render(it);
        }
        else
        {
            this->draw_game_screen(it);
        }
    }
}

void XTREME_BATTLE____ENGAGE::draw_game_screen(Cubios::Screen *it)
{
    int id = it->ID();
    int slot = this->screenMap.Slot(id);
    int angle = this->screenMap.Angle(id);

    GFX_setRenderTarget(id);
    GFX_clear(Colors::black);

    if (this->started)
    {
        // Draw background, character spawning visuals, and scene UI per screen
        this->fighterGame.draw(slot, angle);

        // Bullets layer
        BulletDrawer::Draw(this->bullets, slot, angle);
    }

    if (kShowSlotLabels)
    {
        DebugDrawer::SlotLabel(slot, angle);
    }

    if (kShowAxes)
    {
        DebugDrawer::Axes(slot, angle);
    }

    if (kShowTwist)
    {
        DebugDrawer::Twist(angle);
    }

    GFX_render();

    this->draw_soul(it);
}

void XTREME_BATTLE____ENGAGE::draw_soul(Cubios::Screen *it)
{
    if (this->soul.IsOn(this->Module, it->ID()))
    {
        it->Begin(TOPOLOGY_orientation_mode_t::ORIENTATION_MODE_MENU, true);
        it->Add(this->Scene[GfxObjects::soul]);
        it->End();
    }
}

void XTREME_BATTLE____ENGAGE::on_PhysicsTick(const std::array<Cubios::Screen, 3> &screens)
{
    (void)screens;
}

void XTREME_BATTLE____ENGAGE::on_Timer(uint8_t timerID)
{
    (void)timerID;
}

void XTREME_BATTLE____ENGAGE::on_Twist(const Cubios::TOPOLOGY_twistInfo_t &twist)
{
    this->fighterGame.onTwist(twist);
    this->screenMap.Refresh(this->Module);
}

void XTREME_BATTLE____ENGAGE::on_Message(uint32_t type, uint8_t *pkt, u32_t size)
{
}

void XTREME_BATTLE____ENGAGE::on_ExternalMessage(uint8_t *pkt, u32_t size)
{
}

void XTREME_BATTLE____ENGAGE::on_Pat(uint32_t count)
{
}

void XTREME_BATTLE____ENGAGE::on_Close()
{
}