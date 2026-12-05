# NorthVegasRoam

NorthVegasRoam is an in-development open-world life-simulation game set in North Las Vegas.

## Current playable milestone: v1.4.0 streamed 3D world prototype

The Mac desktop app and browser entry point load the self-contained WebGL 2 game at [web/3d.html](web/3d.html).

### Implemented prototype systems
- Third-person 3D camera, keyboard movement, mouse orbit, walking and driving.
- Selectable Maya and Ethan character profiles.
- Procedural neighborhood blocks, roads, homes, commercial lots, desert vegetation and distant mountain silhouettes.
- 500 m × 500 m terrain chunks streamed around the player in a 3 × 3 active neighborhood, with deterministic lot placement across chunk boundaries.
- Locally rendered road segments, curb/sidewalk edges, broken arterial lane markings, and distance-limited landmark, traffic and mountain rendering.
- Procedural lighting with changing sun direction, fog, surface variation and specular highlights.
- More detailed building facades, windows, roof trim and storefronts.
- Ambient traffic vehicles and pedestrian figures.
- Starting property at the 6017 Guild Ct map origin, with a two-storey home massing, garage and EV charger marker.
- Purple electric sports-car prototype with simplified cabin geometry, a Tesla-style dashboard, phone-connected display and entry/exit controls.
- Initial landmarks: Costco Decatur, Star Nursery, CarMax Centennial, MountainView Hospital, St. Elizabeth Ann Seton Church, Lone Mountain, Game Repair Center and a Verizon store.
- Starter phone UI, GPS panel, inventory, garage panel and local browser save data.
- Costco Electronics sample catalogue, checkout using the $600,000 starter Costco-card balance, and purchased item inventory.
- Verizon sample phone catalogue with purchases paid from player cash.
- Basic home and store interior scenes, storefront staff figure, and business hours of 8:00 AM to 9:00 PM.
- Vehicle trunk storage for purchased items.
- Permanent Tesla key, garage-door opener, phone and Costco card inventory items.

Controls: WASD/arrows move, Shift runs on foot, mouse drag orbits the camera, V enters/exits the purple car, E interacts, P opens the phone and I opens inventory. Use Escape to close a panel or leave an interior.

## Build targets

- macOS app: Electron loads `web/3d.html`.
- Windows app: uses the same Electron entry point and game scene.
- Browser test: open `web/3d.html` directly in a WebGL 2-capable browser.
- Nintendo Switch 1 NRO: remains a separate native libnx target and has not yet been upgraded to this 3D implementation.

## Important development status

**This is an expanded 3D prototype, not the finished game.** The scene is still built from procedural primitive geometry and shader effects. The new chunk system improves world organization and rendering scope, but it does not create photorealistic assets. It is more developed than the earlier flat 2D prototype, but it is not photorealistic and does not yet match GTA V-level graphics.

The following requested systems still need substantial work:
- High-fidelity real-world character, vehicle, architecture, road, landscape and interior assets; realistic shadows, reflections, materials and animations.
- Accurate North Las Vegas road layout, surveyed landmark placement and the requested streaming map.
- Fully modeled enterable buildings and furnished rooms throughout the map.
- Complete vehicle physics, accurate Tesla interior/controls, charging behavior and physical keys for every purchased vehicle.
- Full CarPlay-like phone integration in every car.
- Advanced NPC schedules, worker/guest behaviors, realistic traffic AI and life simulation.
- Complete Costco shopping aisles, checkout, item handling and trunk interactions beyond the current sample prototype.
- Complete Verizon phone selection, plans and store interactions.
- CarMax vehicle purchases using verified real-world prices, plus full house purchasing and ownership systems.
- Full persistent save/restore, activities, missions, and end-to-end gameplay QA.
- Native 3D Nintendo Switch 1 implementation and platform-specific optimization.

The current shop catalogue prices are sample in-game values and are **not verified current retail prices**. They must be replaced with researched values before being presented as real-world pricing.

## Release policy

A successful packaging build does not mean the full game is complete. Do not mark the full-game release gate ready until all requested systems are implemented and end-to-end gameplay tests pass. The Mac app and DMG must both remain under 1 GB.
