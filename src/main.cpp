#include "AutoDecoPopup.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

// Adds an "Auto Deco" button into the editor toolbar by hooking EditorUI::init.
class $modify(AutoDecoEditorUIHook, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        auto sprite = ButtonSprite::create("AD", "bigFont.fnt", "GJ_button_05.png", 0.8f);
        auto item = CCMenuItemSpriteExtra::create(
            sprite, new auto_deco::AutoDecoButtonCallback(),
            menu_selector(auto_deco::AutoDecoButtonCallback::onButton));

        item->setID("auto-deco-button"_spr);
        if (auto menu = this->getChildByID("toolbar-menu")) { // common container id
            menu->addChild(item);
            menu->updateLayout();
        } else if (auto menu = getChildByType<CCMenu>(0)) {
            menu->addChild(item);
        } else {
            auto newMenu = CCMenu::create();
            newMenu->addChild(item);
            this->addChild(newMenu, 100);
        }
        return true;
    }
};

$execute {
    log::info("Auto Deco loaded (Geode SDK 6.0.0, GD 2.2091)");
}
