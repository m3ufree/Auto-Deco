#pragma once
#include "DecoPreset.hpp"
#include <Geode/builder/Popup.hpp>
#include <Geode/builder/TextInput.hpp>

namespace auto_deco {

class AutoDecoPopup : public geode::Popup<> {
public:
    static AutoDecoPopup* create();

protected:
    bool setup() override;

    void onGenerate(CCObject*);
    void onSavePreset(CCObject*);
    void onLoadPreset(CCObject*);

    DecoSettings collectSettings() const;

    geode::TextInput* m_idInput = nullptr;
    geode::TextInput* m_densityInput = nullptr;
    geode::TextInput* m_radiusInput = nullptr;
    CCMenuItemToggler* m_symmetryToggle = nullptr;
    CCMenuItemToggler* m_flipToggle = nullptr;
    int m_selectedLayer = static_cast<int>(DecoLayer::Middle);

    // TODO: back-fill UI controls from loaded preset (implement in .cpp)
    void applySettingsToUI(const DecoSettings& s);
};

// Opens the popup from the editor toolbar
class AutoDecoButtonCallback : public CCObject {
public:
    void onButton(CCObject*);
};

}
