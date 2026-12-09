# NorthVegasRoam Unreal Engine 5 project

This directory is the new native game project. It targets Unreal Engine 5.6 and uses C++ as the gameplay foundation. The existing WebGL/Electron prototype remains in the repository as a reference and fallback while systems are rebuilt in Unreal.

## Open the project

1. Install Unreal Engine 5.6 through the Epic Games Launcher on a supported Mac or Windows development machine.
2. Open `NorthVegasRoam.uproject` from this directory.
3. Allow Unreal to generate project files and compile the `NorthVegasRoam` C++ module.
4. Create a level named `NorthVegasRoam_Main` in the Content Browser, save it under `/Game/Maps`, and set it as the Editor Startup Map and Game Default Map in Project Settings.
5. Add a Player Start to the level and press Play.

## Current native foundation

- Native UE5 C++ game module and Editor/Game targets.
- Third-person character with a spring-arm follow camera.
- Keyboard movement, mouse camera look and jump input.
- A native game mode that spawns the NorthVegasRoam player character.
- UE5 rendering defaults enabling Lumen-style dynamic GI/reflections and Virtual Shadow Maps where supported by the selected hardware and project settings.

## Migration status

This is a compile-oriented starter foundation, not a port of the complete WebGL prototype. No North Las Vegas map, Tesla vehicle, home interior, stores, NPC schedules, inventory, phone, purchasing, save system, or finished UI has been migrated yet. Those systems must be rebuilt as Unreal levels, meshes, materials, Blueprints and C++ gameplay systems. The project intentionally does not include placeholder claims that those systems already work.

## Planned implementation order

1. North Las Vegas world map, georeferenced road layout and World Partition streaming.
2. Starting home, player spawn, third-person character animation and interaction framework.
3. Purple electric sports car, enter/exit flow and Chaos Vehicles tuning.
4. Building interiors, business hours and NPC schedules.
5. Phone, inventory, Costco/Verizon shopping, vehicle/property ownership and save-game persistence.
6. Mac and Windows packaging plus in-engine functional tests and gameplay captures.

## Platform/build notes

Unreal Engine is proprietary software distributed under Epic's license. GitHub-hosted runners do not include the Unreal Engine installation. A real packaged build requires an authorized UE5 installation and a configured self-hosted runner or developer machine. The repository's CI can validate project structure without pretending that this is an Unreal compile. The existing 999,000,000-byte Electron/WebGL bundle check does not apply to a UE5 package; UE5's packaged size must be measured after a real cook/package and may be much larger.
