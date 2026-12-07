#pragma once
#include <string>
#include <vector>

namespace auto_deco {

enum class DecoLayer : int { Back = 0, Middle = 1, Front = 2 };

struct DecoSettings {
    // Object IDs of decorations (GD object keys)
    std::vector<int> decoIds = { 144, 459, 462, 1768 };
    float density = 4.0f;      // deco objects per block
    float radius = 60.0f;      // in editor units
    float minScale = 0.5f, maxScale = 1.5f;
    float minRotation = -180.0f, maxRotation = 180.0f;
    bool randomFlipX = false;
    int zLayer = static_cast<int>(DecoLayer::Middle);
    bool symmetric = false;    // mirror around block X
    int zOffset = 5;           // added to block z
};

struct DecoPreset {
    std::string name = "default";
    DecoSettings settings;

    static DecoPreset fromJson(const std::string& text);   // throws on parse error
    std::string toJson() const;
    static bool save(const DecoPreset& preset, const std::string& fileName);
    static std::vector<std::string> listPresets();         // file names in save dir
    static std::string presetPath(const std::string& fileName);
};

}
