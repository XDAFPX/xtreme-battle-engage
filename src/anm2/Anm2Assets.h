#pragma once

#include "Anm2Data.h"
#include <map>
#include <string>

namespace Anm2 {

class AssetManager {
public:
    static AssetManager& getInstance() {
        static AssetManager instance;
        return instance;
    }

    // Initializes default built-in Anm2 templates (character, background decor, interactable items)
    void initDefaults();

    // Loads or registers an AnimatedActor by name
    bool registerActor(const std::string& name, const AnimatedActor& actor);
    bool loadActorFromXml(const std::string& name, const std::string& xmlContent);
    bool loadActorFromFile(const std::string& name, const std::string& filePath);

    const AnimatedActor* getActor(const std::string& name) const;

    // Built-in template getters
    const AnimatedActor* getDefaultCharacterActor() const;
    const AnimatedActor* getDefaultBackgroundDecorActor() const;
    const AnimatedActor* getDefaultSoulActor() const;

private:
    AssetManager() = default;
    std::map<std::string, AnimatedActor> m_actors;
    bool m_initialized = false;
};

} // namespace Anm2
