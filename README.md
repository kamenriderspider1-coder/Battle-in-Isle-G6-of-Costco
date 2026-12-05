# NorthVegasRoam

NorthVegasRoam is an in-development open-world life-simulation project set in North Las Vegas.

## Current playable milestone: WebGL 3D foundation

The desktop app now opens the self-contained [WebGL 3D world](web/3d.html). The browser entry page ([web/index.html](web/index.html)) redirects to that 3D build.

Current features:
- Real-time WebGL 2 3D rendering with a third-person follow camera and mouse orbit.
- Selectable Maya and Ethan character profiles with distinct in-world character models.
- Procedurally generated North Las Vegas-style neighborhood blocks, streets, homes, desert vegetation, distant mountain silhouettes, and commercial lots.
- Starting home lot at the intended 6017 Guild Ct origin, with a two-storey house massing and garage/charger marker.
- Purple electric sports-car model, enter/exit controls, walking and driving movement.
- Initial destination landmarks for Costco Decatur, Star Nursery, CarMax Centennial, MountainView Hospital, St. Elizabeth Ann Seton Church, Lone Mountain, and Game Repair Center.
- Basic interactions, starter cash, inventory, permanent car key and garage-door opener concepts.
- No external runtime libraries, CDN calls, or downloaded assets are required for the 3D scene.

Controls: WASD/arrows move, Shift runs on foot, mouse drag orbits the camera, V enters/exits the car, and E interacts with nearby locations.

## Build targets

- macOS app: Electron loads `web/3d.html`.
- Windows app: uses the same Electron entry point and 3D scene.
- Browser test: open `web/3d.html` directly or use the repository's GitHub Pages configuration if enabled.
- Nintendo Switch 1 NRO: separate native C/libnx target. The current Switch source has not yet been upgraded to the 3D game.

## Important development status

This is a **first 3D vertical slice**, not the complete game. Procedural models and materials establish a real-time 3D foundation but are not photorealistic or equivalent to GTA V graphics. The map is an illustrative compact layout, not a surveyed 1:1 geospatial recreation. The following major systems still need development and verification:
- Detailed high-fidelity art assets, realistic lighting/shadows/reflections, animation, and optimized platform-specific rendering.
- Accurate roads, landmarks, detailed interiors, and enterable buildings.
- Fully functional Tesla cockpit, vehicle physics, charging, keys, and CarPlay-like phone integration.
- NPCs, traffic, business opening hours, workers/visitors, complete shopping/checkout, car and home purchasing.
- Persistent save system, robust mission/activity systems, and gameplay QA.
- Native 3D rendering for Switch 1 and performance-specific optimization.

## Release policy

A successful packaging build does not mean the full game is complete. Do not mark the full-game release gate ready until the requested systems are implemented and end-to-end gameplay tests pass. The Mac app and DMG must both remain under 1 GB.
