#pragma once

#include "FighterConstants.h"
#include "FIghterCharacter.h"
#include "FighterData.h"

namespace Fighter
{
    inline bool CharacterValid(const FighterCharacter &character)
    {
        return character.active && character.id != CharacterId::none && character.health.health > 0.0f;
    }

    inline int CountFighters(const FighterData &data)
    {
        int count = 0;
        for (const FighterCharacter &character : data.characters)
        {
            if (CharacterValid(character))
            {
                ++count;
            }
        }
        return count;
    }

    inline bool DataValid(const FighterData &data)
    {
        int count = CountFighters(data);
        return count >= kMinFighters && data.background > 0 && data.background <= kBackgrouds;
    }

    // Default spawn positions on the cube world space (centered across faces)
    struct SpawnPoint {
        float x;
        float y;
        int slot;
    };

    inline SpawnPoint GetSpawnPoint(int index) {
        // Front face (face 0, slot 0): (720, 720)
        // Right face (face 2, slot 8): (1200, 720)
        // Back face (face 3, slot 12): (1680, 720)
        // Left face (face 4, slot 16): (240, 720)
        // Top face (face 5, slot 20): (720, 240)
        // Bottom face (face 1, slot 4): (720, 1200)
        // Offset diagonals on front face:
        static const SpawnPoint kSpawnPoints[kMaxFighters] = {
            {600.0f, 720.0f, 0},   // P1: Left side of front face
            {840.0f, 720.0f, 1},   // P2: Right side of front face
            {1200.0f, 720.0f, 8},  // P3: Right face
            {240.0f, 720.0f, 16},  // P4: Left face
            {1680.0f, 720.0f, 12}, // P5: Back face
            {720.0f, 240.0f, 20},  // P6: Top face
            {720.0f, 1200.0f, 4},  // P7: Bottom face
            {720.0f, 600.0f, 3}    // P8: Top center front
        };

        if (index >= 0 && index < kMaxFighters) {
            return kSpawnPoints[index];
        }
        return {720.0f, 720.0f, 0};
    }

    inline bool SpawnFighter(FighterData &data, int index, CharacterId id, float worldX, float worldY, int slot = 0)
    {
        if (index < 0 || index >= kMaxFighters) {
            return false;
        }

        data.characters[index].spawn(id, index, worldX, worldY, slot);
        data.activeFighterCount = CountFighters(data);
        return true;
    }

    inline int SpawnCharacter(FighterData &data, CharacterId id, float worldX, float worldY, int slot = 0)
    {
        for (int i = 0; i < kMaxFighters; ++i) {
            if (!data.characters[i].active) {
                if (SpawnFighter(data, i, id, worldX, worldY, slot)) {
                    return i;
                }
            }
        }
        return -1;
    }

    inline void SpawnDefaultSceneFighters(FighterData &data, int count = 2)
    {
        if (count < 2) count = 2;
        if (count > kMaxFighters) count = kMaxFighters;

        static const CharacterId kDefaultRoster[kMaxFighters] = {
            CharacterId::kung_king,
            CharacterId::kung_furi,
            CharacterId::facless,
            CharacterId::kung_king,
            CharacterId::kung_furi,
            CharacterId::facless,
            CharacterId::kung_king,
            CharacterId::kung_furi
        };

        for (int i = 0; i < count; ++i) {
            SpawnPoint sp = GetSpawnPoint(i);
            SpawnFighter(data, i, kDefaultRoster[i], sp.x, sp.y, sp.slot);
        }
    }

    inline void LoadScene(FighterData &data, SceneId scene, int backgroundTheme = 1)
    {
        data.scene = scene;
        data.background = backgroundTheme;
        data.winnerIndex = -1;
        data.matchTimeMs = 0;

        if (scene == SceneId::Battle) {
            SpawnDefaultSceneFighters(data, 2);
        } else if (scene == SceneId::CharacterSelect) {
            // Setup character preview
            for (int i = 0; i < 3; ++i) {
                SpawnPoint sp = GetSpawnPoint(i);
                SpawnFighter(data, i, static_cast<CharacterId>(i), sp.x, sp.y, sp.slot);
            }
        }
    }

    inline void SetBackground(FighterData &data, int backgroundTheme)
    {
        if (backgroundTheme > 0 && backgroundTheme <= kBackgrouds) {
            data.background = backgroundTheme;
        }
    }

    inline FighterData DefaultData()
    {
        FighterData data;
        data.reset();
        LoadScene(data, SceneId::Battle, 1);
        return data;
    }
}