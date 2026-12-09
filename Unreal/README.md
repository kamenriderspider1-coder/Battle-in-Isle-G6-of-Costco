# NorthVegasRoam Unreal Engine 5 project

This directory is the native game project. It targets Unreal Engine 5.6 and uses C++ as the gameplay foundation. The existing WebGL/Electron prototype remains in the repository as a reference while its gameplay systems are rebuilt in Unreal.

## Primary development target: MacBook

The primary development target is macOS on Apple Silicon, including the user's M2 MacBook. The project is configured to build the ARM64 Mac target and uses Unreal's native Metal graphics backend on macOS.

1. Install Unreal Engine 5.6 for macOS through the Epic Games Launcher.
2. Open `NorthVegasRoam.uproject` from this directory.
3. Allow Unreal to generate project files and compile the `NorthVegasRoam` C++ module.
4. Create a level named `NorthVegasRoam_Main` in the Content Browser, save it under `/Game/Maps`, and set it as the Editor Startup Map and Game Default Map in Project Settings.
5. Add a Player Start to the level and press Play.

The current project is a starter foundation. The editor and packaged game must be tested on the actual target Mac before a Mac release is declared ready.

## Package for macOS

Install the matching Unreal Engine 5.6 version and run the following from the repository root:

```bash
export UE_ROOT="/path/to/UE_5.6"
bash Unreal/Scripts/package-macos.sh
```

The script invokes Unreal Automation Tool to build, cook, stage and package the game for the Mac platform. Its default output directory is `Unreal/Build/Mac`; set `OUTPUT_DIR` to change it.

## Current native foundation

- Native UE5 C++ game module and Editor/Game targets.
- Apple Silicon ARM64 Mac target configuration.
- Third-person character with a spring-arm follow camera.
- Keyboard movement, mouse camera look and jump input.
- A native game mode that spawns the NorthVegasRoam player character.
- UE5 rendering defaults enabling dynamic global illumination, reflections and Virtual Shadow Maps where supported by the selected hardware and project settings.

## Migration status

This is a compile-oriented starter foundation, not a port of the complete WebGL prototype. No North Las Vegas map, Tesla vehicle, home interior, stores, NPC schedules, inventory, phone, purchasing, save system, or finished UI has been migrated yet. Those systems must be rebuilt as Unreal levels, meshes, materials, Blueprints and C++ gameplay systems. The project intentionally does not claim that those systems already work.

## Planned implementation order

1. North Las Vegas world map, georeferenced road layout and World Partition streaming.
2. Starting home, player spawn, third-person character animation and interaction framework.
3. Purple electric sports car, enter/exit flow and Chaos Vehicles tuning.
4. Building interiors, business hours and NPC schedules.
5. Phone, inventory, Costco/Verizon shopping, vehicle/property ownership and save-game persistence.
6. Mac packaging, Windows packaging, in-engine functional tests and gameplay captures.

## Platform/build notes

Unreal Engine is proprietary software distributed under Epic's license. GitHub-hosted runners do not include the Unreal Engine installation. A real packaged build requires an authorized UE5 installation and a configured developer machine or self-hosted runner. The repository's hosted CI validates project structure and the Mac packaging script; it does not pretend that this is an Unreal compile or packaged game.

The existing 999,000,000-byte Electron/WebGL bundle check does not apply to a UE5 package. A UE5 package's actual size must be measured after a real cook/package and may be much larger. The existing downloadable Mac installer remains the legacy Electron/WebGL prototype until the Unreal game is migrated, built and tested.
