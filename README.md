# NorthVegasRoam

NorthVegasRoam is an in-development open-world life-simulation game set in North Las Vegas.

## Nintendo Switch 1 native prototype

The Switch target now has a separate SDL2/libnx gameplay implementation in `source/main.c`. It replaces the previous ASCII map with a perspective-projected 3D scene: a road corridor, sidewalks, local-style building blocks, desert landscaping, a player avatar and the purple Roadster. It includes walking/driving movement, a follow camera, controller input, simple destination interactions, and a small in-game HUD.

**Switch controls:** left stick or D-pad to move/steer; A near the Roadster to enter or exit; X to interact; Y for the phone check-in bonus; Start to quit. Keyboard fallback is available in desktop SDL builds: arrows to move, V to enter/exit, E to interact, Escape to quit.

The NRO workflow installs the Switch SDL2 port, compiles the native target, checks that the `.nro` exists, and uploads it as a workflow artifact on every relevant push. This is an early, low-poly playable foundation, not the complete open-world game: the map is still a compact approximation, building interiors, full persistence, advanced vehicle physics, traffic/NPC simulation, multiplayer and hardware play-testing remain unfinished.

## Primary development: Unity 6 HDRP | Legacy WebGL prototype milestone: v2.1.0

The older Mac desktop app and browser entry point load the self-contained WebGL 2 prototype at [web/3d.html](web/3d.html). This is retained for reference while native Unity 6 HDRP development proceeds.

### Implemented prototype systems
- Third-person 3D camera, keyboard movement, mouse orbit, walking and driving.
- Selectable Maya and Ethan character profiles.
- Procedural neighborhood blocks, roads, homes, commercial lots, desert vegetation and distant mountain silhouettes.
- 500 m × 500 m terrain chunks streamed around the player in a 3 × 3 active neighborhood, with deterministic lot placement across chunk boundaries.
- Named North Las Vegas road network replacing the previous repeating generic grid: Decatur Boulevard, Rancho Drive, Simmons Street, Losee Road, Lone Mountain Road, Ann Road, Craig Road, Centennial Parkway, Alexander Road and Cheyenne Avenue.
- Road geometry is clipped to the streamed view distance, with curb edges, broken arterial lane markings and GPS HUD street-name detection.
- v1.9.0 material pass: multi-scale procedural surface detail differentiated for desert ground, asphalt, concrete, stucco, roof surfaces and glazing; material roughness response, specular highlights, fresnel reflections, warm daylight balance, tone mapping and distance haze.
- More detailed layered residential facades with separate garage panels, window frames, sills, trim and exterior fixtures.
- Redesigned electric sports-car silhouette with separate body panels, windshield and rear glass, roof, mirrors, bumpers, headlight and tail-light bars, alloy-style wheels and cabin details.
- Landmark-specific 3D facades guided by reference imagery: Costco's beige warehouse and red/blue fascia, Star Nursery's ribbed garden-center shed and outdoor plant yard, CarMax's tan showroom with white entrance frame and blue/yellow fascia, MountainView Hospital's pale multi-wing facade with vertical blue glass and covered drop-off, and the church's beige stucco front with blue inset and cross.
- Verified address metadata for the starting house, Costco, Star Nursery, CarMax, MountainView Hospital, St. Elizabeth Ann Seton Church and Verizon Craig Road store.
- Ambient traffic vehicles and pedestrian figures.
- Starting property at a private map origin, with a two-storey home massing, garage and EV charger marker.
- Purple electric sports-car prototype with simplified cabin geometry, a Tesla-style dashboard, phone-connected display and entry/exit controls.
- Initial landmarks: Costco Decatur, Star Nursery, CarMax Centennial, MountainView Hospital, St. Elizabeth Ann Seton Church, Lone Mountain, Game Repair Center and a Verizon store.
- Starter phone UI, GPS panel, inventory, garage panel and local browser save data.
- Costco Electronics sample catalogue, checkout using the $600,000 starter Costco-card balance, and purchased item inventory.
- Verizon sample phone catalogue with purchases paid from player cash.
- Basic home and store interior scenes, storefront staff figure, and business hours of 8:00 AM to 9:00 PM.
- Vehicle trunk storage for purchased items.
- Permanent Tesla key, garage-door opener, phone and Costco card inventory items.

Controls: On foot, WASD or arrow keys move and Shift runs. In the car, W/S accelerate or reverse and A/D steer. Drag the mouse on the game view to orbit the camera. V enters/exits the car, E interacts, P opens the phone and I opens inventory. Repeated keydown events no longer toggle the car repeatedly. Use Escape to close a panel or leave an interior.

## Current native engine direction\n\nThe primary native game project is now [Unity 6 HDRP](Unity/README.md). Unity HDRP is selected for high-fidelity physically based rendering while retaining macOS Apple Silicon support through Metal. The earlier Unreal project is retained as a historical experiment and is no longer the active engine. The Unity folder currently contains an early playable source foundation and procedural blockout, not a finished realistic game.\n\n## Build targets

- macOS app: Electron loads `web/3d.html`.
- Windows app: uses the same Electron entry point and game scene.
- Browser test: open `web/3d.html` directly in a WebGL 2-capable browser.
- Nintendo Switch 1 NRO: remains a separate native libnx target and has not yet been upgraded to this 3D implementation.

## Important development status

**This is an expanded 3D prototype, not the finished game.** The scene still uses procedural primitive geometry and shader effects. The v1.7.0 through v1.9.0 work improves shading, procedural material detail, model detail and landmark-specific scene composition, but it does not add imported high-detail PBR texture maps, advanced shadow mapping, ray tracing, or GTA V-scale art production. The new landmark models are original geometry guided by publicly visible reference photos, not photo textures copied into the installer. The streamed chunk system and named-street layout improve world organization and geographic direction, but they do not create photorealistic assets. It is more developed than the earlier flat 2D prototype, but it is not photorealistic and does not yet match GTA V-level graphics.

The following requested systems still need substantial work:
- A production asset pipeline with high-detail original or properly licensed character, vehicle, architecture, road, landscape and interior models; PBR texture maps, shadow mapping, reflection probes, animation rigs and cinematic post-processing.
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

A successful packaging build does not mean the full game is complete. Do not mark the full-game release gate ready until all requested systems are implemented and end-to-end gameplay tests pass. The full-game Mac DMG must be exactly 999,000,000 bytes (999 MB decimal). The full-game publishing workflow rejects any other size. A successful prototype build does not satisfy this requirement.

## Real-world map reference and accuracy

The v1.5.0 road layout uses the City of North Las Vegas / RTC regional transportation map and Clark County street-centerline map as public geographic references:

- [RTC / City of North Las Vegas Comprehensive Master Transportation Plan, Figure 22](https://www.rtcsnv.com/projects-initiatives/wp-content/uploads/sites/4/2025/03/2024-06-Report_FINAL_SM.pdf)
- [Clark County Street Centerline Map, Las Vegas Valley](https://maps.clarkcountynv.gov/gisplot_pdfs/gis/GI5.7.1_Street_Centerline_Valley.pdf)

The game uses an original, simplified local-coordinate road layout based on those named real streets. It does not copy Google Maps imagery, tiles, or proprietary map data. **The current road coordinates and landmark positions are approximate game placements, not GPS-surveyed positions or a street-for-street Google Maps reconstruction.** Exact road curvature, intersections, parcel outlines, building footprints and verified landmark coordinates remain future map-data work.


## Landmark research and visual references (v1.6.0)

The following public sources were checked for the building identity, address and visible architectural features. The game uses original 3D geometry inspired by these references; third-party photos are not redistributed as game textures without permission.

- Starting home: private residential reference in the Las Vegas area (exact address and street name intentionally omitted from public project files) (2-storey stucco home, tile roof, three-car garage).
- Costco Centennial: [official warehouse listing, 6555 N Decatur Blvd](https://www.costco.com/w/-/NV/LASVEGAS/737) and [storefront photo reference](https://www.loc8nearme.com/nevada/las-vegas/costco/156172/).
- Star Nursery North: [official Ann Road & Simmons location, 2600 W Ann Rd](https://www.starnursery.com/locations/) and [North Las Vegas garden-center photo references](https://www.loc8nearme.com/nevada/north-las-vegas/star-nursery-garden-and-rock-centers/7643593/).
- CarMax Centennial: [official store page, 4900 N Rancho Dr](https://www.carmax.com/stores/6074) and [exterior photo reference](https://www.loc8nearme.com/nevada/las-vegas/carmax/756487/).
- MountainView Hospital: [official address and directions, 3100 N Tenaya Way](https://www.sunrisehealthinfo.com/locations/mountainview-hospital/about-us/contact-us) and [entrance photo reference](https://www.fox5vegas.com/2026/04/13/mountainview-hospital-conduct-mass-casualty-emergency-drill/).
- St. Elizabeth Ann Seton Church: [parish address, 1811 Pueblo Vista Dr](https://www.seaslv.org/) and [exterior photo reference](https://catholicchurch.directory/gallery/3389_1684975178.jpg).
- Verizon Craig Road: [1735 W Craig Rd, North Las Vegas](https://www.verizon.com/stores/details/nevada/north-las-vegas/1735-w-craig-rd-1933148/).

Game-world landmark coordinates are still approximate and need a separate GPS/geospatial placement pass. Game Repair Center's exact address was not independently verified, so its current placement remains provisional.


## v1.8.0 landmark environment pass

The v1.8.0 source update expands the landmark scenes using original WebGL geometry informed by public visual references:

- **Costco Centennial:** broad warehouse massing, layered facade bands, entrance glazing, stone-like base, cart apron, bollards, service/tire-center wing, loading doors, rooftop equipment, parking bays, light poles, parked cars and palms.
- **Star Nursery:** warehouse-style garden-center building, open-sided shade bays, support frames, plant tables, flower groupings, landscape-rock bins, desert shrubs, parking and palms.
- **CarMax Centennial:** showroom glazing, tall entrance portal, peaked canopy beams, blue/yellow sign panels, side display windows, service frontage, marked parking and rows of display cars.
- **MountainView Hospital:** multi-wing campus massing, blue-green glass cores, window grids, covered drop-off canopy, columns, wayfinding panel, benches, bollards, desert planters, palms and parking.
- **St. Elizabeth Ann Seton:** warm stucco parish facade, inset mosaic feature, entry portico, columns, steps, stained-glass-style windows, cross and courtyard landscaping.
- **Verizon / Game Repair Center:** separate tenant storefront treatment, glazing grids, sign bands, awnings, planters, parking and parked vehicles.

The source references include the [official Costco Centennial listing](https://www.costco.com/warehouse-locations/-737.html), [Costco-area aerial/site reference](https://images1.showcase.com/d2/67b3wW1HdxhGnOYNiXXgqgItViLMvB3ML3WQYV-Y0kw/document.pdf#page=1), [Star Nursery Ann Road location](https://www.starnursery.com/locations/), [CarMax Centennial store page](https://www.carmax.com/stores/6074), [MountainView Hospital entrance reference](https://www.fox5vegas.com/2026/04/13/mountainview-hospital-conduct-mass-casualty-emergency-drill/), and [St. Elizabeth Ann Seton front-entry photo on Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Saint_Elizabeth_Ann_Seton_Las_Vegas_Nevada_Front_Entry.jpg).

These references guide building silhouettes, visible facade details and landscape composition. The project does not redistribute the reference photos as textures. The current renderer still uses primitive meshes and procedural shading, so the result remains an early 3D prototype and is not equivalent to GTA V. Photorealistic materials, high-detail imported models, shadow maps, reflections, physically based rendering, character rigs, animation and dense world dressing remain future work.


## Game preview gallery

Visual previews are stored in [code/Game Previews](code/Game%20Previews/). They show the intended NorthVegasRoam art direction and are clearly labeled as concept art rather than gameplay screenshots. Future visible gameplay updates should add or refresh the matching preview images in that folder.

## v2.1.0 Northwest Las Vegas map-boundary update

The playable area has been expanded and reshaped around the user-defined northwest Las Vegas boundary:
- North/northwest perimeter follows the US 95 / I-11 corridor toward the Skye Canyon Park Drive interchange.
- East perimeter follows the highway edge beyond the MountainView Hospital / Tenaya area and includes the Target at 6371 N Decatur Blvd.
- South perimeter runs through the Cheyenne Avenue / Star Nursery area, including 7330 W Cheyenne Ave and the Target at 3210 N Tenaya Way.
- West/southwest perimeter includes the Elizabeth Avenue / Teton Avenue church area and CC-215 / I-215 near Lone Mountain Road Exit 32.
- Added named road segments for Tenaya Way, Rainbow Boulevard, Durango Drive, Buffalo Drive, Jones Boulevard, Decatur Boulevard, Rancho Drive, Simmons Street, Grand Teton Drive, Elkhorn Road, Centennial Parkway, Ann Road, Lone Mountain Road, Craig Road, Cheyenne Avenue, Alexander Road, Guild Court, Elizabeth Avenue, Teton Avenue and Pueblo Vista Drive.
- Player and vehicle movement are constrained to the selected playable-area polygon.
- Added both Target destinations and corrected the Star Nursery map landmark to the Northwest location at 7330 W Cheyenne Ave.

**Geographic accuracy note:** this is a first-pass local-coordinate game map. The perimeter and street centerlines are approximate placements, not a downloaded or surveyed GIS street network. The starting home is represented only as a private local origin and its street address is not embedded in the public project files. Official reference pages used to confirm named destinations include [Target North Decatur](https://www.target.com/sl/las-vegas-n-decatur/2569), [Target Las Vegas NW](https://www.target.com/sl/las-vegas-nw/826), [Star Nursery Northwest](https://www.starnursery.com/locations/), [MountainView Hospital](https://www.sunrisehealthinfo.com/locations/mountainview-hospital/about-us/contact-us), and [NDOT's US 95 northwest corridor project](https://nevadaus95nw.mplshdrpi.com/). This update does not claim Google Maps-level parcel, road-curve or building-footprint fidelity.

## v2.0.0 gameplay systems update

This update adds working in-game purchasing and ownership flows to the existing WebGL prototype:

- Costco Electronics & Gaming now has an expanded catalog and deducts purchases from the separate Costco card balance.
- Verizon, Star Nursery and Game Repair Center have working catalogs. Nursery purchases now use the correct catalog and all purchases deduct cash, enter inventory and persist in the local save.
- CarMax Centennial now offers a set of sample in-game vehicles for purchase. Purchased vehicles are added to garage ownership and receive a vehicle-key inventory item.
- The phone's real-estate app now offers three additional properties with purchase prices, ownership checks, cash deductions and save persistence.
- The browser smoke test now checks a real property purchase and verifies the cash deduction.

This is a gameplay-systems milestone, not a claim that the project is already a photorealistic GTA V-scale game. The renderer, world assets, character animation, full building interiors, advanced traffic/NPC simulation, online multiplayer and complete map fidelity remain in development. Vehicle and property catalogs use sample game prices. The Mac build must still pass its automated tests and exact 999,000,000-byte installed-app size check before it can be called verified.
