#pragma once
#include "DecoPreset.hpp"
#include <Geode/Geode.hpp>

namespace auto_deco {

class DecoGenerator {
public:
    // Generates decorations around blocks in the level, respecting settings.
    // Returns number of objects actually created.
    static int generate(LevelEditorLayer* lel, EditorUI* ui, const DecoSettings& settings);

    // Batched version: defers the run by one frame via queueInMainThread
    // (geode::Task was removed in SDK 6.0.0).
    static void generateBatched(LevelEditorLayer* lel, EditorUI* ui,
                                const DecoSettings& settings,
                                int batchSize = 100);

    static bool isBlockLike(GameObject* obj);

private:
    static cocos2d::CCPoint randomPointInRadius(const cocos2d::CCPoint& center, float radius);
    static void applyRandomTransform(GameObject* deco, const DecoSettings& s);
    static void setZLayer(GameObject* deco, const DecoSettings& s, GameObject* ref);
};

}
