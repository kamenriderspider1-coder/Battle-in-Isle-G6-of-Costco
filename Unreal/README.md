# NorthVegasRoam Unreal Engine 5 project

NorthVegasRoam is being rebuilt as a native Unreal Engine 5.6 C++/Blueprint game. The Unreal project is under active development in this directory. The older WebGL/Electron prototype remains in the repository as a legacy reference and is not the target implementation.

## Open the project on the M2 Mac

1. Install Unreal Engine 5.6 for macOS through the Epic Games Launcher.
2. Open `Unreal/NorthVegasRoam.uproject`.
3. Allow Unreal to compile the `NorthVegasRoam` C++ module.
4. Open the project startup map and press Play.

The project targets Apple Silicon ARM64 and uses Unreal's Metal renderer. Rendering features must still be verified on the actual Mac and may be adjusted for performance and platform support.

## Current playable foundation

The first native UE5 gameplay milestone now includes:

- Native C++ game module, game mode, and third-person player character.
- Runtime-generated 3D neighborhood blockout created by an Unreal actor.
- Starting two-story house massing, three-car garage area, driveway, and yard.
- A purple electric sports-car visual prototype parked by the starting driveway.
- A local road, sidewalks, lane markings, neighborhood houses, trees, and street furniture blockout.
- A Costco warehouse and parking-lot blockout.
- Keyboard movement, mouse camera look, jump, and gamepad movement/look/jump bindings.
- A line-trace interaction system using E or the gamepad left-face button.
- A starting Costco balance of $600,000.
- A working sample checkout interaction that deducts a purchase from the balance and adds the item to the player's inventory.
- A starting Tesla-key inventory flag and garage-door interaction state.

The environment is intentionally an early gameplay blockout made from Unreal Engine basic meshes. It is not yet a photorealistic recreation, finished architectural model, drivable Chaos Vehicle, or complete North Las Vegas map. The vehicle is currently a visual prototype, not a physics-driven car.

## Current controls

| Action | Keyboard | Controller |
|---|---|---|
| Move | WASD | Left stick |
| Look | Mouse | Right stick |
| Jump | Space | Bottom face button |
| Interact | E | Left face button |

The project uses Unreal's legacy axis/action mappings for this initial input pass. Enhanced Input migration and full controller remapping remain future work.

## Current interaction prototype

Look at a marked interaction object and press E:

- The Costco checkout sample purchases a gaming accessory for $129.99.
- The player balance starts at $600,000.
- The sample purchase deducts from that balance and records the item in the character inventory.
- The Tesla key interaction adds the starting key to the inventory.
- The garage control toggles its open/closed interaction state and reports the result.

These are initial C++ gameplay foundations. The balance and inventory are not yet connected to a persistent SaveGame system or a finished HUD/phone UI.

## Packaging for macOS

Install the matching Unreal Engine 5.6 version and run from the repository root:

```bash
export UE_ROOT="/path/to/UE_5.6"
bash Unreal/Scripts/package-macos.sh
```

The script invokes Unreal Automation Tool to build, cook, stage, and package for Mac. Its default output directory is `Unreal/Build/Mac`; set `OUTPUT_DIR` to change it.

A real package requires an authorized UE5.6 installation. GitHub-hosted runners do not include Unreal Engine by default. A developer Mac with UE5.6 or a properly configured self-hosted runner is required for a real Unreal compile and package.

## Remaining major work

The current milestone is not the complete game. Still required:

1. Replace the primitive blockout with a geographically grounded North Las Vegas World Partition map.
2. Build detailed, enterable house interiors and the complete 4,429-square-foot starting home.
3. Implement a real Chaos Vehicle with a detailed purple Tesla-style exterior and interior, driving, keys, charging, and garage storage.
4. Build detailed Costco interiors, product shelves, checkout UI, and shopping inventory.
5. Add enterable businesses, NPC navigation/behavior, and business hours.
6. Build the smartphone, CarPlay-style vehicle interface, property ownership, and banking systems.
7. Implement SaveGame persistence for player, money, inventory, keys, vehicles, properties, and settings.
8. Add polished UI, animation, audio, lighting, materials, and performance optimization.
9. Capture screenshots from the actual running Unreal game.
10. Compile, launch, test, and package native Mac and Windows builds.

## Exact application-size requirement

The requested 999,000,000-byte target refers to the installed macOS `.app` bundle, not the DMG. It has not been achieved or verified for the Unreal project. A UE5 packaged game may be substantially larger than the legacy Electron prototype. Do not remove required game assets to force an artificial size match. Measure a real packaged build first and report the actual result.

## Quality rules

- A passing project-structure workflow is not an Unreal compile.
- A successful compile is not proof that gameplay works.
- Do not call a primitive blockout photorealistic or complete.
- Do not claim the Tesla is drivable until a real vehicle pawn and controls are implemented and tested.
- Do not publish a Mac or Windows package until it launches and passes its platform checks.
- Preserve the existing game requirements and build working systems incrementally.
