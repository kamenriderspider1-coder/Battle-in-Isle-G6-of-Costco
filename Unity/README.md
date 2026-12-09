# NorthVegasRoam | Unity 6 HDRP

NorthVegasRoam is moving to **Unity 6 with the High Definition Render Pipeline (HDRP)** as its primary game engine. This replaces Unreal Engine as the intended development path. The old WebGL/Electron build is legacy and must not be presented as the current game.

Unity 6 supports Apple Silicon development on macOS and uses Metal. Unity's documentation also lists HDRP as compatible with macOS using Metal. See:
- https://docs.unity.com/en-us/engine/6000.0/manual/platform-specific/apple-mac/macos-requirements-and-compatibility
- https://docs.unity.com/en-us/engine/6000.6/manual/platform-specific/cross-platform-features/graphics-apis/metal/requirements-and-compatibility

## Open the project

1. Install a Unity 6 Editor release compatible with the package versions in `Packages/manifest.json`.
2. Open this `Unity` directory as the project in Unity Hub.
3. Let Unity resolve the High Definition Render Pipeline package in `Packages/manifest.json`.
4. Open **Window > Rendering > Render Pipeline Wizard** and use its HDRP section to create/fix the HDRP Asset and Global Settings.
5. Assign the HDRP Asset as the Default Render Pipeline in **Edit > Project Settings > Graphics**. Set Color Space to **Linear** in Player settings. HDRP falls back to Built-in rendering if no HDRP Asset is assigned.
6. Set **Active Input Handling** to **Input Manager (Old)** or **Both** for this first prototype's keyboard/mouse controls.
7. Open Play mode. The runtime bootstrap creates an initial playable environment.

The initial scripts are an early playable foundation, not a finished photorealistic game. HDRP must be configured in the Editor using the Render Pipeline Wizard before the scene uses HDRP lighting and materials. The generated buildings and car are geometry blockouts. They must be replaced with detailed, licensed assets and geographically accurate models before the game can be called realistic.

## Session-based starting Tesla

The starting vehicle is selected from the session player count by `NVRSessionSettings`:

- Exactly 2 players: purple Tesla Roadster, intended for the two-player split-screen setup.
- More than 2 players: purple Tesla Model S Plaid.
- One player: Roadster is the current fallback.

The session/lobby layer must call `NVRSessionSettings.ConfigurePlayerCount(count)` with the actual connected player count before `NVRWorldBootstrap` builds the world. The current prototype does not yet implement a complete split-screen input/camera system or multiplayer lobby, so this selection logic is in place but the full multiplayer experience is not finished. The generated vehicle shapes are still rough procedural prototypes, not licensed production vehicle models.

## Original procedural asset pack

`Assets/Scripts/World/NVRProceduralAssetPack.cs` adds original Unity-generated geometry at runtime and is called automatically by `NVRWorldBootstrap`. It adds Tesla exterior and cabin details (LED lamps, mirrors, handles, alloy-wheel accents, seats and dashboard), starting-home facade trim and garage details, desert shrubs/cacti/Palo Verde-style trees, streetlights and a road sign, plus Costco facade/loading-bay details, entrance bollards, retail rack bays, product boxes and shopping carts. A further environment-detail pass adds raised road curbs, reflective lane dashes, asphalt patch variation, crosswalk bars, layered residential window/garage trim, starting-home facade accents, and individually marked Costco parking stalls. Materials are generated with HDRP/Lit when available and Standard as a fallback. These are original procedural prototype assets made from editable Unity primitives, not photogrammetry, scanned real-world assets, or production-quality imported models. They add environmental depth and surface detail, but they do not yet meet the requested photorealistic GTA-style target. They need visual review in the Unity Editor, detailed custom meshes, high-resolution PBR textures, and performance profiling.

## First playable foundation

- Third-person player movement, mouse camera look, sprint, jump, and E interaction.
- Starting house and three-car garage blockout.
- Purple Tesla-style vehicle visual prototype and starting key pickup.
- Costco warehouse, parking lot, electronics shelf blockout, and sample checkout.
- Starting Costco balance of $600,000 and a working purchase/inventory prototype.
- Basic neighborhood road, sidewalks, houses, and desert landscaping.
- Vehicle physics controller foundation using WheelColliders (requires a properly authored vehicle prefab and wheel setup).

## Realism production requirements

The target is a detailed, geographically recognizable North Las Vegas open world, not a primitive-generated mockup. The following work remains essential:

1. Create a surveyed, GIS-aligned road and parcel layout for the requested map boundaries.
2. Build or license high-quality PBR assets for the actual houses, storefronts, roads, sidewalks, street signs, parking lots, desert plants, and interiors.
3. Build the starting house to the requested approximately 4,429 sq ft, two stories, and three-car garage, with complete enterable interiors.
4. Replace the Tesla blockout with a properly licensed detailed vehicle model, interior, materials, lights, audio, and a tuned WheelCollider/vehicle physics setup.
5. Implement enterable stores, NPC navigation and schedules, traffic, shopping, properties, phone UI, CarPlay-style vehicle UI, and persistent SaveGame data.
6. Use HDRP physically based materials, high quality shadows, reflection probes, volumetric fog where practical, baked lighting, occlusion culling, LODs, and streaming.
7. Profile on the actual M2 Mac and tune render quality to the hardware. HDRP on Mac uses Metal; hardware ray tracing features must not be assumed to be available.
8. Capture screenshots from the actual running Unity game and test packaged builds before publishing.

## Controls

- WASD: move
- Mouse: look
- Left Shift: sprint
- Space: jump
- E: interact
- Escape: release / recapture cursor

## Builds

Target:
- macOS Apple Silicon ARM64 application and DMG.
- Windows 64-bit build.

A real Unity build requires a Unity Editor installation and appropriate platform modules. GitHub-hosted runners do not automatically include a licensed Unity Editor. Use a properly configured licensed build environment or self-hosted runner for actual player builds.

## Exact application-size target

The requested installed macOS application target is exactly 999,000,000 bytes. It is not verified for the Unity build. Measure the installed `.app` bundle and mounted DMG separately. Never remove required assets or claim success without an actual byte-count check.

## Quality rule

A static source check is not a Unity compile. A successful compile is not proof of working gameplay. Report the exact level of testing completed and do not call a blockout photorealistic.
