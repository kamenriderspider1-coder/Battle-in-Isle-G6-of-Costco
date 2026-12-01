# NorthVegasRoam Map Layout Reference

This document records the map layout shown in the user-provided satellite-style reference image for the NorthVegasRoam game. It is a **layout guide**, not surveyed GIS data or a finished 3D map.

## Design goals
- Keep the world geography and destination relationships believable and consistent with the reference.
- Preserve the visible arrangement of neighborhoods, roads, parks/open space, and commercial blocks.
- Render the world as a 3D environment; do not use the reference image as a flat ground texture.
- Use a faster-than-real-life driving feel while keeping destinations in place. Driving time is intentionally not 1:1 with real life.
- The provided image is not committed as a binary asset in this change; use it as a visual reference when building the map.

## Reference layout, north at top
- **North residential belt:** large residential subdivisions across the top, with the starting neighborhood marker in the upper-central area.
- **CC-215 Beltway:** east-west highway across the upper-middle area.
- **Lone Mountain:** prominent mountain/park feature in the western half.
- **W. Ann Rd:** east-west arterial along the lower side of the Lone Mountain area.
- **Elkhorn Rd:** east-west arterial across the center/lower-middle area.
- **N. Decatur Blvd:** north-south arterial near the center-right.
- **Commercial district:** large warehouse and parking areas east of N. Decatur Blvd, north of Elkhorn Rd.
- **Costco Wholesale:** commercial warehouse landmark in the upper portion of the commercial district.
- **Star Nursery:** commercial nursery landmark in the commercial district, south of Costco.
- **CarMax Centennial:** dealership landmark farther east/southeast, near the US-95 corridor.
- **US-95 corridor:** diagonal freeway/major corridor through the eastern half of the reference.
- **MountainView Hospital:** larger institutional site in the lower-central/eastern area.
- **St. Elizabeth Ann Seton Church:** landmark in the lower-west area near W. Ann Rd.

## Implementation notes
1. Create road centerlines and junctions as driveable geometry, with sidewalks, curbs, markings, and collision.
2. Populate residential blocks with varied house models, driveways, yards, and local streets; avoid repeating a single obvious asset.
3. Model commercial buildings and parking lots with recognizable footprints and entrances.
4. Create terrain and mountain silhouettes in the west, including the Lone Mountain feature.
5. Implement landmark markers and a minimap that reflect the actual world-space placement.
6. Keep driving speed and vehicle handling arcade-friendly; do not shorten geographic distances just to reduce trip time.
7. Use chunk streaming/LOD and conservative Switch memory budgets.
8. Treat the reference as approximate placement guidance. Verify coordinates, roads, and site footprints against appropriate public map data before claiming geographic exactness.

## Current prototype status
The repository is currently a small libnx console-map prototype. This document does not itself implement 3D geometry, GPS/geospatial data, vehicle physics, streaming, or the rendered minimap.
