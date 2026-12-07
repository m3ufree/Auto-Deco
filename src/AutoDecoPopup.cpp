#include "AutoDecoPopup.hpp"
#include "DecoGenerator.hpp"

using namespace geode::prelude;

namespace auto_deco {

AutoDecoPopup* AutoDecoPopup::create() {
    auto ret = new AutoDecoPopup();
    if (ret->initAnchored(320.f, 260.f)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool AutoDecoPopup::setup() {
    setTitle("Auto Deco");

    // SDK 6.0.0: TextInputDelegate is REMOVED. Use filters + callbacks.
    m_idInput = TextInput::create(160.f, "Deco IDs (comma separated)", "chatFont.fnt");
    m_idInput->setCommonFilter(CommonFilter::Uint); // digits + comma typed manually
    m_mainLayer->addChildAtPosition(m_idInput, Anchor::Top, { 0.f, -55.f });

    m_densityInput = TextInput::create(120.f, "Density", "chatFont.fnt");
    m_densityInput->setNumericMode(true);
    m_densityInput->setCommonFilter(CommonFilter::Int);
    m_mainLayer->addChildAtPosition(m_densityInput, Anchor::Left, { 75.f, -20.f });

    m_radiusInput = TextInput::create(120.f, "Radius", "chatFont.fnt");
    m_radiusInput->setNumericMode(true);
    m_radiusInput->setCommonFilter(CommonFilter::Int);
    m_mainLayer->addChildAtPosition(m_radiusInput, Anchor::Right, { -75.f, -20.f });

    m_symmetryToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(AutoDecoPopup::onGenerate), 0.7f);
    m_flipToggle = CCMenuItemToggler::createWithStandardSprites(
        this, menu_selector(AutoDecoPopup::onGenerate), 0.7f);

    auto generateBtn = ButtonSprite::create("Generate", "bigFont.fnt", "GJ_button_01.png");
    auto generateItem = CCMenuItemSpriteExtra::create(generateBtn, this, menu_selector(AutoDecoPopup::onGenerate));
    auto saveBtn = ButtonSprite::create("Save", "bigFont.fnt", "GJ_button_02.png");
    auto saveItem = CCMenuItemSpriteExtra::create(saveBtn, this, menu_selector(AutoDecoPopup::onSavePreset));
    auto loadBtn = ButtonSprite::create("Load", "bigFont.fnt", "GJ_button_02.png");
    auto loadItem = CCMenuItemSpriteExtra::create(loadBtn, this, menu_selector(AutoDecoPopup::onLoadPreset));

    auto menu = CCMenu::create();
    menu->addChild(generateItem); menu->addChild(saveItem); menu->addChild(loadItem);
    menu->alignItemsHorizontallyWithPadding(12.f);
    m_mainLayer->addChildAtPosition(menu, Anchor::Bottom, { 0.f, 35.f });

    return true;
}

DecoSettings AutoDecoPopup::collectSettings() const {
    DecoSettings s;
    if (m_idInput) {
        auto str = m_idInput->getString();
        s.decoIds.clear();
        size_t start = 0;
        while (start < str.size()) {
            size_t end = str.find(',', start);
            if (end == std::string::npos) end = str.size();
            try { s.decoIds.push_back(std::stoi(str.substr(start, end - start))); }
            catch (...) {}
            start = end + 1;
        }
    }
    if (m_densityInput) { try { s.density = std::stof(m_densityInput->getString()); } catch (...) {} }
    if (m_radiusInput)  { try { s.radius  = std::stof(m_radiusInput->getString()); }  catch (...) {} }
    s.symmetric = m_symmetryToggle && m_symmetryToggle->isToggled();
    s.randomFlipX = m_flipToggle && m_flipToggle->isToggled();
    s.zLayer = m_selectedLayer;
    return s;
}

void AutoDecoPopup::onGenerate(CCObject*) {
    auto lel = LevelEditorLayer::get();
    auto ui  = EditorUI::get();
    if (!lel || !ui) return;
    int count = DecoGenerator::generate(lel, ui, collectSettings());
    Notification::create(fmt::format("Auto Deco: {} objects created", count),
                         NotificationIcon::Success)->show();
}

void AutoDecoPopup::onSavePreset(CCObject*) {
    DecoPreset preset;
    preset.name = "my-preset";
    preset.settings = collectSettings();
    if (DecoPreset::save(preset, preset.name + ".json"))
        Notification::create("Preset saved", NotificationIcon::Success)->show();
    else
        Notification::create("Preset save failed", NotificationIcon::Error)->show();
}

void AutoDecoPopup::onLoadPreset(CCObject*) {
    auto presets = DecoPreset::listPresets();
    if (presets.empty()) {
        Notification::create("No presets found", NotificationIcon::Warning)->show();
        return;
    }
    // TODO: internal preset chooser list. For now, load the first one.
    auto file = asp::fs::readString(DecoPreset::presetPath(presets[0]));
    if (file.isErr()) {
        Notification::create("Read failed", NotificationIcon::Error)->show();
        return;
    }
    try {
        DecoPreset p = DecoPreset::fromJson(file.unwrap());
        applySettingsToUI(p.settings); // TODO: implement UI back-fill
        Notification::create("Preset loaded", NotificationIcon::Success)->show();
    } catch (std::exception& e) {
        Notification::create(e.what(), NotificationIcon::Error)->show();
    }
}

void AutoDecoPopup::applySettingsToUI(const DecoSettings& s) {
    // TODO: fill m_idInput / m_densityInput / m_radiusInput / toggles from settings
}

// ---- Toolbar button callback ----
void AutoDecoButtonCallback::onButton(CCObject*) {
    AutoDecoPopup::create()->show();
}

}
