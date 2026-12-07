#include "DecoGenerator.hpp"
#include <Geode/Geode.hpp>

using namespace geode::prelude;

namespace auto_deco {

// Object IDs that the generator treats as "blocks" to decorate around.
// Extensible: solid blocks are ids 1 and 3; users may add more later.
static bool blockId(int id) {
    return id == 1 || id == 3; // block, platform/slab
}

bool DecoGenerator::isBlockLike(GameObject* obj) {
    if (!obj || obj->m_isGroupParent) return false;
    if (blockId(obj->m_objectID)) return true;
    auto name = obj->getClassName();
    return name == "BlockGameObject";
}

CCPoint DecoGenerator::randomPointInRadius(const CCPoint& c, float r) {
    float angle = randf() * 2.f * M_PI;
    float dist  = std::sqrt(randf()) * r; // uniform over disc
    return c + CCPoint{ std::cos(angle) * dist, std::sin(angle) * dist };
}

void DecoGenerator::applyRandomTransform(GameObject* deco, const DecoSettings& s) {
    static std::mt19937 rng{ std::random_device{}() };
    float scale = std::uniform_real_distribution<float>(s.minScale, s.maxScale)(rng);
    deco->setScale(scale);
    float rot = std::uniform_real_distribution<float>(s.minRotation, s.maxRotation)(rng);
    deco->setRotation(rot);
    if (s.randomFlipX && (rng() % 2))
        deco->setScaleX(-deco->getScaleX());
}

void DecoGenerator::setZLayer(GameObject* deco, const DecoSettings& s, GameObject* ref) {
    // Simple deterministic layering: offset relative to the reference block's Z.
    deco->m_zOrder = ref ? ref->m_zOrder + s.zOffset + s.zLayer : s.zOffset + s.zLayer;
    // TODO: HSV tint randomization via deco->m_baseColor / m_detailColor.
}

int DecoGenerator::generate(LevelEditorLayer* lel, EditorUI* ui, const DecoSettings& s) {
    if (!lel || !ui || s.decoIds.empty()) return 0;

    int maxPerRun = static_cast<int>(Mod::get()->getSettingValue<int64_t>("max-objects-per-run"));
    int created = 0;

    for (auto obj : CCArrayExt<GameObject*>(lel->m_objects)) {
        if (!isBlockLike(obj)) continue;
        if (created >= maxPerRun) {
            log::warn("Auto Deco: hit max-objects-per-run cap ({})", maxPerRun);
            break;
        }

        int n = std::max(1, static_cast<int>(s.density));
        for (int i = 0; i < n && created < maxPerRun; ++i) {
            int decoId = s.decoIds[rng() % s.decoIds.size()];
            CCPoint pos = randomPointInRadius(obj->getPosition(), s.radius);

            // EditorUI::createObject registers the object in the editor undo stack,
            // so standard EditorUI::undo()/redo() works out of the box.
            // NOTE: verify exact signature against GD 2.2091 bindings (EditorUI.hpp).
            auto deco = ui->createObject(decoId, pos, true);
            if (!deco) continue;

            applyRandomTransform(deco, s);
            setZLayer(deco, s, obj);

            if (s.symmetric) {
                auto mirrored = ui->createObject(decoId, { 2 * obj->getPosition().x - pos.x, pos.y }, true);
                if (mirrored) {
                    applyRandomTransform(mirrored, s);
                    mirrored->setScaleX(-mirrored->getScaleX());
                    setZLayer(mirrored, s, obj);
                }
            }
            ++created;
        }
    }
    log::info("Auto Deco: created {} deco objects", created);
    return created;
}

void DecoGenerator::generateBatched(LevelEditorLayer* lel, EditorUI* ui,
                                    const DecoSettings& s, int batchSize) {
    if (!lel || !ui) return;
    // SDK 6.0.0: geode::Task is removed. Simple deferred run instead.
    struct BatchState { LevelEditorLayer* lel; EditorUI* ui; DecoSettings s; int batchSize; };
    auto state = new BatchState{ lel, ui, s, batchSize };
    Loader::get()->queueInMainThread([state]() {
        generate(state->lel, state->ui, state->s);
        delete state;
    });
}

}
