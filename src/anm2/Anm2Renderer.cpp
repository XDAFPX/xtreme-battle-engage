#include "Anm2Renderer.h"
#include <cmath>

namespace Anm2 {

void Renderer::preloadAssets(AnimatedActor& actor) {
    for (auto& sheet : actor.spritesheets) {
        if (!sheet.path.empty()) {
            // Strip any folder prefixes if asset loader uses base filename
            std::string filename = sheet.path;
            size_t slashPos = filename.find_last_of("/\\");
            if (slashPos != std::string::npos) {
                filename = filename.substr(slashPos + 1);
            }
            int32_t assetId = Cubios::GFX_getAssetId(filename.c_str());
            if (assetId == -1 || static_cast<uint32_t>(assetId) == 0xFFFFFFFF) {
                assetId = Cubios::GFX_getAssetId(sheet.path.c_str());
            }
            sheet.assetId = assetId;
        }
    }
}

void Renderer::render(const Player& player, float worldX, float worldY, const RenderOptions& options) {
    const AnimatedActor* actor = player.getActor();
    const Animation* anim = player.getCurrentAnimation();
    if (!actor || !anim) return;

    renderActorFrame(*actor, *anim, player.getCurrentFrameTime(), worldX, worldY, options);
}

void Renderer::renderActorFrame(const AnimatedActor& actor, const Animation& anim, int frameTime, float worldX, float worldY, const RenderOptions& options) {
    Frame rootFrame = anim.rootAnimation.getFrameAtTime(frameTime);
    if (!rootFrame.visible) return;

    // Root coordinate evaluation
    float rootX = worldX + rootFrame.xPosition * options.customScaleX;
    float rootY = worldY + rootFrame.yPosition * options.customScaleY;
    float rootScaleX = (rootFrame.xScale / 100.0f) * options.customScaleX;
    float rootScaleY = (rootFrame.yScale / 100.0f) * options.customScaleY;
    float rootRot = rootFrame.rotation + options.customRotation;
    float rootAlpha = (rootFrame.alphaTint / 255.0f);

    for (const auto& la : anim.layerAnimations) {
        if (!la.visible) continue;

        const Layer* layer = actor.findLayer(la.layerId);
        if (!layer) continue;

        Frame lFrame = la.getFrameAtTime(frameTime);
        if (!lFrame.visible) continue;

        float finalScaleX = rootScaleX * (lFrame.xScale / 100.0f);
        float finalScaleY = rootScaleY * (lFrame.yScale / 100.0f);
        float finalRot = rootRot + lFrame.rotation;
        float finalAlpha = rootAlpha * (lFrame.alphaTint / 255.0f);

        // Position with pivot
        float drawX = rootX + lFrame.xPosition * rootScaleX - (lFrame.xPivot * finalScaleX);
        float drawY = rootY + lFrame.yPosition * rootScaleY - (lFrame.yPivot * finalScaleY);

        int cropW = lFrame.width > 0 ? lFrame.width : 32;
        int cropH = lFrame.height > 0 ? lFrame.height : 32;

        const Spritesheet* sheet = actor.findSpritesheet(layer->spritesheetId);
        int32_t assetId = -1;
        if (sheet) {
            if (sheet->assetId >= 0 && static_cast<uint32_t>(sheet->assetId) != 0xFFFFFFFF) {
                assetId = sheet->assetId;
            } else {
                std::string fname = sheet->path;
                size_t slashPos = fname.find_last_of("/\\");
                if (slashPos != std::string::npos) fname = fname.substr(slashPos + 1);
                assetId = Cubios::GFX_getAssetId(fname.c_str());
                if (assetId == -1 || static_cast<uint32_t>(assetId) == 0xFFFFFFFF) {
                    assetId = Cubios::GFX_getAssetId(sheet->path.c_str());
                }
            }
        }

        uint32_t opacity = static_cast<uint32_t>(finalAlpha * 255.0f);
        if (opacity > 255) opacity = 255;

        uint32_t scaleXInt = static_cast<uint32_t>(std::abs(finalScaleX) * 100.0f);
        uint32_t scaleYInt = static_cast<uint32_t>(std::abs(finalScaleY) * 100.0f);
        uint32_t rotInt = static_cast<uint32_t>(static_cast<int>(finalRot) % 360);

        uint32_t mirror = Cubios::MIRROR_BLANK;
        if (options.flipX || finalScaleX < 0.0f) mirror = Cubios::MIRROR_X;
        if (options.flipY || finalScaleY < 0.0f) mirror = (mirror == Cubios::MIRROR_X) ? Cubios::MIRROR_XY : Cubios::MIRROR_Y;

        if (assetId != -1 && static_cast<uint32_t>(assetId) != 0xFFFFFFFF) {
            if (lFrame.width > 0 && lFrame.height > 0) {
                Cubios::GFX_drawSubImage(
                    assetId,
                    static_cast<int32_t>(drawX),
                    static_cast<int32_t>(drawY),
                    static_cast<uint32_t>(lFrame.xCrop),
                    static_cast<uint32_t>(lFrame.yCrop),
                    static_cast<uint32_t>(cropW),
                    static_cast<uint32_t>(cropH),
                    opacity,
                    0, // colorKey
                    scaleXInt,
                    scaleYInt,
                    rotInt,
                    mirror
                );
            } else {
                Cubios::GFX_drawImage(
                    assetId,
                    static_cast<int32_t>(drawX),
                    static_cast<int32_t>(drawY),
                    opacity,
                    0,
                    scaleXInt,
                    scaleYInt,
                    rotInt,
                    mirror
                );
            }
        } else {
            // Fallback rendering using primitive shapes with tinted color
            uint32_t tintColor = options.colorTint;
            uint32_t r = (static_cast<uint32_t>(lFrame.redTint) * ((tintColor >> 16) & 0xFF)) / 255;
            uint32_t g = (static_cast<uint32_t>(lFrame.greenTint) * ((tintColor >> 8) & 0xFF)) / 255;
            uint32_t b = (static_cast<uint32_t>(lFrame.blueTint) * (tintColor & 0xFF)) / 255;
            uint32_t a = (opacity * ((tintColor >> 24) & 0xFF)) / 255;
            uint32_t combinedColor = (a << 24) | (r << 16) | (g << 8) | b;

            int32_t rw = static_cast<int32_t>(cropW * std::abs(finalScaleX));
            int32_t rh = static_cast<int32_t>(cropH * std::abs(finalScaleY));
            Cubios::GFX_drawRectangle(static_cast<int32_t>(drawX), static_cast<int32_t>(drawY), rw, rh, combinedColor);
        }
    }
}

} // namespace Anm2
