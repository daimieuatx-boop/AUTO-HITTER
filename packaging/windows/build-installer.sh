#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
APP_DIR="$ROOT_DIR/build-win-juce7/AutoTuneLive_artefacts/Release"
NSI_FILE="$ROOT_DIR/packaging/windows/AutoTuneLiveInstaller.nsi"
OUTPUT_SETUP="$ROOT_DIR/Auto-Tune-LIVE-Setup.exe"
PACKAGING_OUTPUT="$ROOT_DIR/packaging/windows/Auto-Tune-LIVE-Setup.exe"

required_files=(
  "$APP_DIR/Auto Tune LIVE.exe"
  "$APP_DIR/libgcc_s_seh-1.dll"
  "$APP_DIR/libstdc++-6.dll"
)

for file in "${required_files[@]}"; do
  if [[ ! -f "$file" ]]; then
    echo "Missing required file: $file"
    echo "Build the app first and ensure runtime DLLs are copied."
    exit 1
  fi
done

pushd "$ROOT_DIR" >/dev/null
makensis -V3 "$NSI_FILE"
popd >/dev/null

if [[ -f "$PACKAGING_OUTPUT" ]]; then
  mv -f "$PACKAGING_OUTPUT" "$OUTPUT_SETUP"
fi

if [[ -f "$OUTPUT_SETUP" ]]; then
  echo "Created installer: $OUTPUT_SETUP"
else
  echo "Installer build did not produce expected output: $OUTPUT_SETUP"
  exit 1
fi

