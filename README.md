# Battle-in-Isle-G6-of-Costco / NorthVegasRoam

Early Nintendo Switch 1 homebrew prototype, built with devkitPro/libnx.

## Included
- Native Switch NRO build configuration (Makefile)
- GitHub Actions workflow to compile on pushes and manual runs
- Simple text-console neighborhood map and player marker
- D-pad movement, A toggles walking/driving mode, X interaction message, B status message, Plus exits

## Status and limitations
This is a **very early console prototype**, not the finished open-world game. It does not yet include 3D rendering, real map/geodata, actual vehicles or driving physics, business interiors, NPC schedules, inventory, save system, or complete game mechanics. The current map is a tiny placeholder.

## Build
Use a devkitPro environment with Switch devkitA64 and libnx installed:
```sh
make
```

The expected output is `NorthVegasRoam.nro`.

The GitHub Actions workflow builds on pushes to `main` and can also be started manually from the Actions tab. If the build succeeds, the NRO is uploaded as a workflow artifact.

## Map layout reference

The user-provided satellite-style map layout has been recorded in [`docs/NORTHVEGASROAM_MAP_REFERENCE.md`](docs/NORTHVEGASROAM_MAP_REFERENCE.md). It outlines the intended neighborhoods, road corridors, and landmarks. This is a design reference only; the current console prototype does not yet render this map in 3D. The reference image itself was not added as a binary file in this commit.
