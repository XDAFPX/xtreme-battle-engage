#include <stdint.h>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include <memory>

#include "AppManager.h"
#include "XTREME_BATTLE____ENGAGE.h"

using namespace Cubios;
using namespace Cubios::Math;
using namespace Cubios::Gfx;

static const float kCell = 240.0f;
static const float kWorldW = 1920.0f;
static const float kWorldH = 1440.0f;
static const float kBeltTop = 480.0f;
static const float kBeltBottom = 960.0f;
static const float kDegToRad = 0.0174532925f;
static const float kAngleSign = 1.0f;
static const bool kShowSlotLabels = true;
static const bool kShowAxes = false;
static const bool kShowTwist = false;

static const int kSlotX[24] = {3, 2, 2, 3, 3, 3, 2, 2, 4, 4, 5, 5, 7, 7, 6, 6, 0, 1, 1, 0, 2, 3, 3, 2};
static const int kSlotY[24] = {3, 3, 2, 2, 4, 5, 5, 4, 3, 2, 2, 3, 2, 3, 3, 2, 2, 2, 3, 3, 0, 0, 1, 1};
static const int kFaceRot[6] = {0, -90, 90, -90, 180, 180};
static const int kBeltFace[4] = {4, 0, 2, 3};

static int face_at(float x, float y)
{
    if (x < 0.0f || y < 0.0f || x >= kWorldW || y >= kWorldH)
    {
        return -1;
    }

    int cx = (int)(x / kCell);
    int cy = (int)(y / kCell);

    if (cy == 2 || cy == 3)
    {
        return kBeltFace[cx / 2];
    }

    if (cx == 2 || cx == 3)
    {
        return cy < 2 ? 5 : 1;
    }

    return -1;
}

static bool cross_edge(int from, float &x, float &y, float &vx, float &vy)
{
    float nx = x;
    float ny = y;
    float nvx = vx;
    float nvy = vy;

    if (from == 5 && x < 480.0f)
    {
        nx = y;
        ny = 960.0f - x;
        nvx = vy;
        nvy = -vx;
    }
    else if (from == 5 && x >= 960.0f)
    {
        nx = 1440.0f - y;
        ny = x - 480.0f;
        nvx = -vy;
        nvy = vx;
    }
    else if (from == 5 && y < 0.0f)
    {
        nx = 2400.0f - x;
        ny = 480.0f - y;
        nvx = -vx;
        nvy = -vy;
    }
    else if (from == 1 && x < 480.0f)
    {
        nx = 1440.0f - y;
        ny = x + 480.0f;
        nvx = -vy;
        nvy = vx;
    }
    else if (from == 1 && x >= 960.0f)
    {
        nx = y;
        ny = 1920.0f - x;
        nvx = vy;
        nvy = -vx;
    }
    else if (from == 1 && y >= kWorldH)
    {
        nx = 2400.0f - x;
        ny = 2400.0f - y;
        nvx = -vx;
        nvy = -vy;
    }
    else if (from == 4 && y < kBeltTop)
    {
        nx = 960.0f - y;
        ny = x;
        nvx = -vy;
        nvy = vx;
    }
    else if (from == 4 && y >= kBeltBottom)
    {
        nx = y - 480.0f;
        ny = 1440.0f - x;
        nvx = vy;
        nvy = -vx;
    }
    else if (from == 2 && y < kBeltTop)
    {
        nx = y + 480.0f;
        ny = 1440.0f - x;
        nvx = vy;
        nvy = -vx;
    }
    else if (from == 2 && y >= kBeltBottom)
    {
        nx = 1920.0f - y;
        ny = x;
        nvx = -vy;
        nvy = vx;
    }
    else if (from == 3 && y < kBeltTop)
    {
        nx = 2400.0f - x;
        ny = 480.0f - y;
        nvx = -vx;
        nvy = -vy;
    }
    else if (from == 3 && y >= kBeltBottom)
    {
        nx = 2400.0f - x;
        ny = 2400.0f - y;
        nvx = -vx;
        nvy = -vy;
    }
    else
    {
        return false;
    }

    x = nx;
    y = ny;
    vx = nvx;
    vy = nvy;
    return true;
}

static void world_to_local(int slot, int angle, float wx, float wy, float &lx, float &ly)
{
    float dx = wx - (kSlotX[slot] * kCell + kCell * 0.5f);
    float dy = wy - (kSlotY[slot] * kCell + kCell * 0.5f);
    float a = (kAngleSign * angle - kFaceRot[slot / 4]) * kDegToRad;
    float c = cosf(a);
    float s = sinf(a);

    lx = kCell * 0.5f + dx * c - dy * s;
    ly = kCell * 0.5f + dx * s + dy * c;
}

static void local_to_world(int slot, int angle, float lx, float ly, float &wx, float &wy)
{
    float dx = lx - kCell * 0.5f;
    float dy = ly - kCell * 0.5f;
    float a = (kFaceRot[slot / 4] - kAngleSign * angle) * kDegToRad;
    float c = cosf(a);
    float s = sinf(a);

    wx = kSlotX[slot] * kCell + kCell * 0.5f + dx * c - dy * s;
    wy = kSlotY[slot] * kCell + kCell * 0.5f + dx * s + dy * c;
}

static void wrap_belt(float &x, float y)
{
    if (y >= kBeltTop && y < kBeltBottom)
    {
        while (x < 0.0f)
        {
            x += kWorldW;
        }
        while (x >= kWorldW)
        {
            x -= kWorldW;
        }
    }
}

static bool in_net(float x, float y)
{
    if (x < 0.0f || y < 0.0f || x >= kWorldW || y >= kWorldH)
    {
        return false;
    }

    int cx = (int)(x / kCell);
    int cy = (int)(y / kCell);

    if (cy == 2 || cy == 3)
    {
        return true;
    }

    return cx == 2 || cx == 3;
}

void OnInit(Cubios::AppManager &appMgr)
{
    XTREME_BATTLE____ENGAGE *theApp = new XTREME_BATTLE____ENGAGE();

    appMgr.SetApplication(theApp, "QVVRvhew5r");

    theApp->InitializeResources();
}

XTREME_BATTLE____ENGAGE::XTREME_BATTLE____ENGAGE()
{
    this->gameState = GameState::boss_battle;

    this->splashScreen = new Cubios::Splashscreen(this, Cubios::SplsParms::e_LeadersDataType::typeNumber);
    this->soul = {0, 6, 120.0f, 120.0f, 6.0f};

    this->bullets.count = 0;
    this->screenSlot.fill(0);
    this->screenAngle.fill(0);
    this->started = false;
    this->hits = 0;
    this->invulnUntil = 0;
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

    if (this->splashScreen != nullptr)
    {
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
}

void XTREME_BATTLE____ENGAGE::on_Tick(uint32_t currentTime, uint32_t deltaTime)
{
    this->refresh_topology();

    if (!this->started)
    {
        this->refresh_topology();

        this->spawn_bullet(720.0f, 720.0f, 0.0f, 120.0f, 40.0f);
        // this->spawn_bullet(720.0f, 720.0f, 120.0f, 0.0f, 40.0f);
        // this->spawn_bullet(720.0f, 720.0f, 120.0f, 120.0f, 40.0f);
        // this->spawn_bullet(720.0f, 720.0f, -60.0f, 120.0f, 40.0f);
        // this->spawn_bullet(720.0f, 240.0f, 0.0f, 100.0f, 8.0f);
        // this->spawn_bullet(240.0f, 600.0f, 90.0f, 60.0f, 8.0f);

        this->started = true;
    }

    this->splashScreen->Tick(currentTime, deltaTime);

    this->update_bullets(deltaTime);
    this->check_soul_hits(currentTime);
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
            draw_game_screen_1(it);
        }
    }
}

void XTREME_BATTLE____ENGAGE::draw_game_screen_1(Cubios::Screen *it)
{
    int id = it->ID();

    GFX_setRenderTarget(id);

    draw_background();
    draw_bullets(this->screenSlot[id], this->screenAngle[id]);

    if (kShowSlotLabels)
    {
        char label[16];
        snprintf(label, sizeof(label), "%d.%d", this->screenSlot[id] / 4, this->screenSlot[id] % 4);
        GFX_drawText(120, 200, 20, this->screenAngle[id], text_align_t::TEXT_ALIGN_CENTER, Colors::cyan, label);
    }
    if (kShowAxes)
    {
        draw_debug_axes(this->screenSlot[id], this->screenAngle[id]);
    }

    if (kShowTwist)
    {
        draw_debug_twist(id);
    }

    if (this->Module == this->soul.moudle && (uint32_t)id == this->soul.screen)
    {
        char hitText[16];
        snprintf(hitText, sizeof(hitText), "%d", this->hits);
        GFX_drawText(120, 40, 20, 0, text_align_t::TEXT_ALIGN_CENTER, Colors::white, hitText);
    }

    GFX_render();

    draw_soul(it);
}

void XTREME_BATTLE____ENGAGE::move_soul(const Cubios::TOPOLOGY_twistInfo_t &twist)
{

    // this->soul.screen = twist.screen;
}
void XTREME_BATTLE____ENGAGE::refresh_topology()
{
    for (uint32_t s = 0; s < 3; ++s)
    {
        TOPOLOGY_place_t place;
        TOPOLOGY_getPlace(this->Module, s, TOPOLOGY_orientation_mode_t::ORIENTATION_MODE_MENU, &place);

        if (place.face < 0 || place.face >= 6 || place.position < 0 || place.position >= 4)
        {
            continue;
        }

        this->screenSlot[s] = place.face * 4 + place.position;
        this->screenAngle[s] = TOPOLOGY_getAngle(this->Module, s, TOPOLOGY_orientation_mode_t::ORIENTATION_MODE_MENU);
    }
}

void XTREME_BATTLE____ENGAGE::draw_background()
{
    GFX_clear(black);
}

void XTREME_BATTLE____ENGAGE::draw_soul(Cubios::Screen *it)
{
    if (it->ID() == this->soul.screen && this->Module == this->soul.moudle)
    {
        it->Begin(TOPOLOGY_orientation_mode_t::ORIENTATION_MODE_MENU, true);
        it->Add(this->Scene[GfxObjects::soul]);
        it->End();
    }
}

void XTREME_BATTLE____ENGAGE::draw_debug_twist(int id)
{

    TOPOLOGY_twistInfo_t last_twist;
    TOPOLOGY_getTwist(&last_twist);

    char label[16];
    snprintf(label, sizeof(label), "%d.%d", last_twist.direction, last_twist.screen);
    GFX_drawText(120, 200, 20, this->screenAngle[id], text_align_t::TEXT_ALIGN_BOTTOM_CENTER, Colors::yellow, label);
}

void XTREME_BATTLE____ENGAGE::draw_debug_axes(int slot, int angle)
{
    float cx = kSlotX[slot] * kCell + kCell * 0.5f;
    float cy = kSlotY[slot] * kCell + kCell * 0.5f;
    float ox;
    float oy;
    float rx;
    float ry;
    float dx;
    float dy;

    world_to_local(slot, angle, cx, cy, ox, oy);
    world_to_local(slot, angle, cx + 60.0f, cy, rx, ry);
    world_to_local(slot, angle, cx, cy - 60.0f, dx, dy);

    GFX_drawLine((int32_t)ox, (int32_t)oy, (int32_t)rx, (int32_t)ry, 4, 0xFFFF0000);
    GFX_drawLine((int32_t)ox, (int32_t)oy, (int32_t)dx, (int32_t)dy, 4, 0xFF00FF00);
}

void XTREME_BATTLE____ENGAGE::draw_bullets(int slot, int angle)
{
    if (!this->started)
    {
        return;
    }

    for (int i = 0; i < this->bullets.count; ++i)
    {
        float lx;
        float ly;
        float r = this->bullets.radius[i];

        world_to_local(slot, angle, this->bullets.x[i], this->bullets.y[i], lx, ly);

        if (lx + r < 0.0f || lx - r > kCell || ly + r < 0.0f || ly - r > kCell)
        {
            continue;
        }

        GFX_drawRectangle((int32_t)(lx - r), (int32_t)(ly - r), (int32_t)(2.0f * r), (int32_t)(2.0f * r), Colors::white);
    }
}

void XTREME_BATTLE____ENGAGE::spawn_bullet(float x, float y, float vx, float vy, float radius)
{
    if (this->bullets.count >= kMaxBullets)
    {
        return;
    }

    int i = this->bullets.count++;

    this->bullets.x[i] = x;
    this->bullets.y[i] = y;
    this->bullets.vx[i] = vx;
    this->bullets.vy[i] = vy;
    this->bullets.radius[i] = radius;
}

void XTREME_BATTLE____ENGAGE::remove_bullet(int index)
{
    int last = --this->bullets.count;

    this->bullets.x[index] = this->bullets.x[last];
    this->bullets.y[index] = this->bullets.y[last];
    this->bullets.vx[index] = this->bullets.vx[last];
    this->bullets.vy[index] = this->bullets.vy[last];
    this->bullets.radius[index] = this->bullets.radius[last];
}

void XTREME_BATTLE____ENGAGE::update_bullets(uint32_t deltaTime)
{
    if (deltaTime > 100)
    {
        deltaTime = 100;
    }

    float dt = deltaTime * 0.001f;
    int i = 0;

    while (i < this->bullets.count)
    {
        int from = face_at(this->bullets.x[i], this->bullets.y[i]);

        this->bullets.x[i] += this->bullets.vx[i] * dt;
        this->bullets.y[i] += this->bullets.vy[i] * dt;

        wrap_belt(this->bullets.x[i], this->bullets.y[i]);

        bool alive = face_at(this->bullets.x[i], this->bullets.y[i]) >= 0;

        if (!alive)
        {
            alive = cross_edge(from, this->bullets.x[i], this->bullets.y[i], this->bullets.vx[i], this->bullets.vy[i]) &&
                    face_at(this->bullets.x[i], this->bullets.y[i]) >= 0;
        }

        if (alive)
        {
            ++i;
        }
        else
        {
            this->remove_bullet(i);
        }
    }
}

void XTREME_BATTLE____ENGAGE::check_soul_hits(uint32_t currentTime)
{
    if (this->Module != this->soul.moudle || currentTime < this->invulnUntil)
    {
        return;
    }

    float sx;
    float sy;

    local_to_world(this->screenSlot[this->soul.screen], this->screenAngle[this->soul.screen], this->soul.x, this->soul.y, sx, sy);

    for (int i = 0; i < this->bullets.count; ++i)
    {
        float dx = this->bullets.x[i] - sx;
        float dy = this->bullets.y[i] - sy;
        float reach = this->bullets.radius[i] + this->soul.radius;

        if (dx * dx + dy * dy <= reach * reach)
        {
            ++this->hits;
            this->invulnUntil = currentTime + 1000;
            return;
        }
    }
}

void XTREME_BATTLE____ENGAGE::on_PhysicsTick(const std::array<Cubios::Screen, 3> &screens)
{
}

void XTREME_BATTLE____ENGAGE::on_Timer(uint8_t timerID)
{
}

void XTREME_BATTLE____ENGAGE::on_Twist(const Cubios::TOPOLOGY_twistInfo_t &twist)
{
    this->gameState = GameState::boss_battle;
    this->refresh_topology();
    this->move_soul(twist);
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