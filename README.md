# NEXO: Ciudad Vertical

Base jugable de un RPG de mundo abierto cyberpunk para **Unreal Engine 5**, escrita en C++ y preparada para Blueprints. Todo el slice, la interfaz y la documentacion estan en espanol.

El vertical slice es el distrito **Puerto Neon**: una metropoli densa de crepusculo y noche, con lluvia, neon, trafico aereo, NPCs, dron companero, hackeo, misiones ramificadas y HUD sci-fi.

## Que incluye

1. Arquitectura del proyecto y estructura de carpetas.
2. Clases C++ listas para compilar: personaje, camara, dron NEXO, combate, hackeo, misiones, clima, distrito, NPCs, vehiculos, HUD y audio.
3. Configuracion de Lumen, Nanite, niebla volumetrica, post-proceso, materiales PBR/neon y shaders de lluvia.
4. Guia para abrir, compilar y probar en Unreal Engine 5.

## Arranque rapido

1. Abre `NexoCiudad/NexoCiudad.uproject` con Unreal Engine 5.4+.
2. Acepta compilar el modulo C++.
3. Pulsa Play. El GameMode genera Puerto Neon aunque el mapa inicial sea `Entry`.
4. Opcional: ejecuta `Content/Python/generar_assets_nexo.py` para crear materiales, Blueprints y el mapa del distrito.

Guia completa: [Docs/GUIA_COMPILACION.md](Docs/GUIA_COMPILACION.md)

## Documentacion

- [Arquitectura](Docs/ARQUITECTURA.md)
- [Direccion de arte](Docs/DIRECCION_DE_ARTE.md)
- [Blueprints](Docs/BLUEPRINTS.md)
- [Controles](Docs/CONTROLES.md)
- [Compilacion y prueba](Docs/GUIA_COMPILACION.md)

## Controles esenciales

WASD mover, Shift correr, Ctrl dash, Espacio saltar/parkour, V camara, clic izquierdo disparar, E hackear, Q escaner, 1/2/3 habilidades, R orden a NEXO, F vehiculo.

## Nota de produccion

Este repositorio es la base jugable y la arquitectura AAA. El look fotorrealista final se alcanza sustituyendo las mallas procedurales por kits Nanite, MetaHumans, Niagara y audio de produccion, sin reescribir los sistemas C++.
