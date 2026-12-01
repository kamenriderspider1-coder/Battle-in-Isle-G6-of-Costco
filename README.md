# NorthVegasRoam

Nintendo Switch 1 homebrew prototype (libnx) plus browser-playable HTML prototype.

## Character selection
At a new game, choose one of two playable characters: **Maya** (female, dark wavy hair, blue casual jacket) or **Ethan** (male, short textured hair, green casual jacket). The browser prototype shows custom portrait cards and changes the player avatar styling. The Switch prototype also includes a simple startup character-selection screen. These are prototype/vector representations, not realistic 3D character models yet.\n\n## Browser build\nOpen [web/index.html](web/index.html) or download it and open in a browser. Features include:
- Simplified top-down roaming map and keyboard movement
- Walking/driving toggle with different movement speeds
- Destination selection/navigation indicator
- Basic interactions, shop purchases, cash, inventory
- Home rest/energy recovery and park activity
- Outfit and hair choices
- Local browser save/load using localStorage
- In-game clock and timed activity starter

Controls: WASD/arrows move, E interact, V toggle driving. UI buttons provide shops, wardrobe, destinations, saving/loading.

## Switch NRO
Native console prototype controls:
- D-pad movement, A walking/driving toggle
- L/R destination selection, X interaction, Y quick shop
- Minus outfit toggle, ZL save / ZR load (RAM only; lost on exit)
- Clock, money, energy, inventory status

Build in devkitPro/devkitA64: `make`. Expected output: `NorthVegasRoam.nro`.
GitHub Actions builds on pushes to main and uploads an NRO artifact if the build succeeds. The current Actions run failed with `make: No targets. Stop.`; the NRO artifact was not produced. Build setup needs repair.

## Limitations
These are prototypes, not the finished game. The HTML map is a simplified illustrative 2D layout, not an exact surveyed map. The native Switch version is a text-console prototype and lacks 3D rendering, real road geodata, vehicle physics, interiors, simulated NPCs, online multiplayer, and persistent Switch save data. HTML saves use browser localStorage; timed activities are simple.

## Map reference
See [docs/NORTHVEGASROAM_MAP_REFERENCE.md](docs/NORTHVEGASROAM_MAP_REFERENCE.md) for the intended map layout.
