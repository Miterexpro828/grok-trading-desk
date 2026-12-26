#!/usr/bin/env bash
set -euo pipefail

RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
PROYECTO="$RAIZ/NexoCiudad/NexoCiudad.uproject"

if [[ -z "${UE5_ROOT:-}" ]]; then
  echo "Define UE5_ROOT con la ruta de Unreal Engine 5. Ejemplo:"
  echo "  export UE5_ROOT=/opt/UnrealEngine"
  exit 1
fi

"$UE5_ROOT/Engine/Build/BatchFiles/Linux/Build.sh" NexoCiudadEditor Linux Development -Project="$PROYECTO" -WaitMutex
echo "Compilacion de editor terminada."
