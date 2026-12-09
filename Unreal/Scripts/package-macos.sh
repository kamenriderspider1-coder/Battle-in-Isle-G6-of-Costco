#!/usr/bin/env bash
set -euo pipefail

# Package the native NorthVegasRoam Unreal project for Apple Silicon macOS.
# Run from the repository root with UE_ROOT pointing at an installed UE 5.6 folder.
REPO_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
PROJECT_FILE="$REPO_ROOT/Unreal/NorthVegasRoam.uproject"
UE_ROOT="${UE_ROOT:-}"
OUTPUT_DIR="${OUTPUT_DIR:-$REPO_ROOT/Unreal/Build/Mac}"

if [[ -z "$UE_ROOT" ]]; then
  echo "Set UE_ROOT to your Unreal Engine 5.6 installation, for example:" >&2
  echo '  export UE_ROOT="/Users/Shared/Epic Games/UE_5.6"' >&2
  exit 2
fi

UAT="$UE_ROOT/Engine/Build/BatchFiles/RunUAT.sh"
if [[ ! -x "$UAT" ]]; then
  echo "Unreal Automation Tool not found or not executable: $UAT" >&2
  exit 2
fi

mkdir -p "$OUTPUT_DIR"
"$UAT" BuildCookRun \
  -project="$PROJECT_FILE" \
  -noP4 \
  -platform=Mac \
  -clientconfig=Shipping \
  -build \
  -cook \
  -stage \
  -pak \
  -archive \
  -archivedirectory="$OUTPUT_DIR" \
  -utf8output

echo "UE5 macOS package output: $OUTPUT_DIR"
