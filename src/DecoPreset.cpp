#include "DecoPreset.hpp"
#include <Geode/Geode.hpp>
#include <asp/fs.hpp>
#include <matjson3.hpp>

using namespace geode::prelude;

namespace auto_deco {

std::string DecoPreset::presetPath(const std::string& fileName) {
    // asp::fs::Path for all path joins — std::filesystem is gone in SDK 6.0.0
    auto dir = asp::fs::Path(dirs::getSaveDir().c_str()) / "auto-deco";
    return (dir / fileName).string();
}

DecoPreset DecoPreset::fromJson(const std::string& text) {
    auto parsed = matjson::parse(text);
    if (parsed.isErr()) throw std::runtime_error("Bad preset JSON");
    auto j = parsed.unwrap();
    DecoPreset p;
    if (auto n = j["name"].asString(); n.isOk()) p.name = n.unwrap();
    auto& s = p.settings;
    if (auto a = j["decoIds"].asArray(); a.isOk())
        for (auto& v : a.unwrap())
            if (auto i = v.asInt(); i.isOk()) s.decoIds.push_back(static_cast<int>(i.unwrap()));
    if (auto v = j["density"].asDouble(); v.isOk()) s.density = static_cast<float>(v.unwrap());
    if (auto v = j["radius"].asDouble(); v.isOk()) s.radius = static_cast<float>(v.unwrap());
    if (auto v = j["minScale"].asDouble(); v.isOk()) s.minScale = static_cast<float>(v.unwrap());
    if (auto v = j["maxScale"].asDouble(); v.isOk()) s.maxScale = static_cast<float>(v.unwrap());
    if (auto v = j["randomFlipX"].asBool(); v.isOk()) s.randomFlipX = v.unwrap();
    if (auto v = j["symmetric"].asBool(); v.isOk()) s.symmetric = v.unwrap();
    if (auto v = j["zOffset"].asInt(); v.isOk()) s.zOffset = static_cast<int>(v.unwrap());
    if (auto v = j["zLayer"].asInt(); v.isOk()) s.zLayer = static_cast<int>(v.unwrap());
    return p;
}

std::string DecoPreset::toJson() const {
    matjson::Array ids;
    for (int id : settings.decoIds) ids.push_back(id);
    matjson::Object j;
    j["name"] = name;
    j["decoIds"] = std::move(ids);
    j["density"] = settings.density;
    j["radius"] = settings.radius;
    j["minScale"] = settings.minScale;
    j["maxScale"] = settings.maxScale;
    j["randomFlipX"] = settings.randomFlipX;
    j["symmetric"] = settings.symmetric;
    j["zOffset"] = settings.zOffset;
    j["zLayer"] = settings.zLayer;
    return matjson::Value(std::move(j)).dump();
}

bool DecoPreset::save(const DecoPreset& preset, const std::string& fileName) {
    auto dir = asp::fs::Path(dirs::getSaveDir().c_str()) / "auto-deco";
    // Result<> handling: asp::fs functions return Result, not bool/errno
    if (!dir.exists()) {
        if (auto r = asp::fs::createDirAll(dir); r.isErr()) {
            log::error("createDirAll failed: {}", r.unwrapErr());
            return false;
        }
    }
    auto res = asp::fs::writeString(dir / fileName, preset.toJson());
    if (res.isErr()) {
        log::error("Preset save failed: {}", res.unwrapErr());
        return false;
    }
    return true;
}

std::vector<std::string> DecoPreset::listPresets() {
    auto dir = asp::fs::Path(dirs::getSaveDir().c_str()) / "auto-deco";
    std::vector<std::string> out;
    if (!asp::fs::exists(dir)) return out;
    // iterDir returns Result<iterator>; iterate with error handling
    auto it = asp::fs::iterDir(dir);
    if (it.isErr()) return out;
    for (auto entry : std::move(it).unwrap()) {
        if (entry.isErr()) continue;
        auto path = entry.unwrap();
        if (path.extension() == ".json") out.push_back(path.filename().string());
    }
    return out;
}

}
