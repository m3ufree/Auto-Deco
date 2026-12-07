# Auto Deco

Geometry Dash mod for **Geode SDK 6.0.0** (target **GD 2.2091**) that automatically places
decorations around blocks in the level editor.

## Features
- "Auto Deco" button in the editor toolbar (opens the settings panel)
- Configurable deco object IDs, density, radius, random scale/rotation/flip
- Z layers: back / middle / front, optional symmetry
- Standard editor Undo/Redo works (objects are created via EditorUI)
- JSON presets, save/load in the game save dir under `auto-deco/`
- Style presets included: **Hell, Candy, Glow, Technical** (see `presets/`)

## Getting the .geode file
Native binaries cannot be committed here. The GitHub Action builds `.geode` automatically:
1. Open **Actions → Build .geode** and run it (or push a `v*` tag for a release).
2. Download the artifact for your platform (Linux / Win64 / macOS).
3. Put the `.geode` file into `<Geometry Dash>/geode/mods/`.

Manual build:
```bash
geode sdk install v6.0.0
geode build
```

## Notes / TODO
- Verify exact `EditorUI::createObject` signature against GD 2.2091 bindings.
- `asp::fs` is used everywhere (std::filesystem is removed in SDK 6.0.0).
- `geode::Task` and `TextInputDelegate` are removed in 6.0.0 and not used.
