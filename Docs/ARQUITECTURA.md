# Arquitectura de NEXO: Ciudad Vertical

Vertical slice de un RPG cyberpunk de mundo abierto en Unreal Engine 5. El distrito jugable se llama **Puerto Neon**.

## Principios

- C++ es la fuente de verdad de gameplay, mundo, combate, misiones y HUD.
- Blueprints heredan de las clases C++ para iteracion de diseno, VFX y ajuste de valores.
- El distrito se genera en tiempo de ejecucion para que el slice sea jugable incluso sin un mapa de arte final.
- Lumen, Nanite, niebla volumetrica y post-proceso cinematografico quedan activos a nivel de proyecto.

## Estructura

```
NexoCiudad/
  NexoCiudad.uproject
  Config/                  Render AAA, input, mapas
  Content/
    Blueprints/            Hijos de las clases C++
    Mapas/                 DistritoPuertoNeon
    Materiales/            PBR, neon, holograma, lluvia
    Python/                Generador de assets de editor
    Shaders/               Funciones HLSL
  Source/NexoCiudad/
    Core/                  GameMode, GameState, GameInstance, tipos
    Personaje/             Personaje y camara
    Dron/                  Companero NEXO
    Combate/               Armas, melee, hackeo, enemigos, proyectiles
    Mundo/                 Distrito, clima, NPCs, terminales
    Misiones/              Campana ramificada y contratos
    RPG/                   Inventario, economia, implantes
    Vehiculos/             Conduccion y trafico
    UI/                    HUD sci-fi
    Audio/                 Synthwave y ambiente procedural
  Shaders/                 Lluvia, asfalto mojado, neon, holograma
```

## Flujo de arranque

1. `ANexoGameMode` siembra el mundo: distrito, clima, audio y PlayerStart.
2. El jugador aparece en la plaza de Puerto Neon.
3. `ANexoPersonaje` crea el dron NEXO, inventario, implantes y la mision principal.
4. `ANexoGeneradorDistrito` instancia rascacielos, calles mojadas, neon, autopista, puentes, NPCs, trafico y terminales.
5. `ANexoClimaDirector` monta sol, cielo, atmosfera, niebla volumetrica, lluvia y ciclo dia/noche.
6. `ANexoHUD` dibuja minimapa, brujula, mision, barras y reputacion.

## Sistemas

| Sistema | Clase | Responsabilidad |
| --- | --- | --- |
| Personaje | `ANexoPersonaje` | Movimiento, dash, parkour, salud, energia |
| Camara | `UNexoCamaraComponent` | Tercera persona cinematografica y primera persona |
| Dron | `ANexoDron` | Orbita, foco, escaneo, hackeo y fuego de apoyo |
| Combate | `UNexoComponenteCombate` | Arma de energia y cuerpo a cuerpo |
| Hackeo | `UNexoComponenteHackeo` | Escaner, EMP, escudo, sobrecarga |
| Misiones | `UNexoSistemaMisiones` | Campana, decision y contrato |
| Clima | `ANexoClimaDirector` | Lluvia, niebla, Lumen nocturno, dia/noche |
| Distrito | `ANexoGeneradorDistrito` | Metrópoli vertical de Puerto Neon |
| HUD | `ANexoHUD` | Interfaz minimalista en espanol |
| Audio | `ANexoAudioDirector` | Capas adaptativas y lluvia |

## Facciones

- Consorcio Aurora
- Kurogane-Kai
- Vigilia Municipal
- Nexo Libre

La decision de la mision principal cambia control del distrito, apagon, toque de queda, intensidad de neon y reputacion.

## Escalado a produccion

El slice usa mallas primitivas y materiales dinamicos para ser jugable de inmediato. El paso a calidad AAA de arte consiste en sustituir esas mallas por kits Nanite, MetaHumans, Niagara de lluvia y Wwise/MetaSounds, conservando las mismas clases C++.
