#!/usr/bin/env bash
set -euo pipefail
RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
if [[ -z "${UE5_ROOT:-}" ]]; then
  echo "Define UE5_ROOT con la ruta de Unreal Engine 5."
  exit 1
fi
"$UE5_ROOT/Engine/Binaries/Linux/UnrealEditor" "$RAIZ/NexoCiudad/NexoCiudad.uproject"
