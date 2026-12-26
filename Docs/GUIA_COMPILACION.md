# Guia para abrir, compilar y probar

## Requisitos

- Unreal Engine 5.4 o superior. El `.uproject` esta marcado como 5.5; si usas otra version, clic derecho en `NexoCiudad.uproject` y **Switch Unreal Engine version**.
- Visual Studio 2022 con "Game development with C++" en Windows, o toolchain de Clang en Linux.
- GPU compatible con DX12 o Vulkan y Lumen. Recomendado: RTX 2070 / RX 6700 o superior.

## Abrir el proyecto

1. Instala Unreal Engine 5 desde Epic Games Launcher.
2. Abre `NexoCiudad/NexoCiudad.uproject`.
3. Si el editor pregunta por modulos, acepta **Yes** para compilar `NexoCiudad`.
4. Espera a que termine la compilacion y la carga de shaders.

## Compilar desde linea de comandos

Windows:

```bat
set UE5_ROOT=C:\Program Files\Epic Games\UE_5.5
Scripts\CompilarWindows.bat
```

Linux:

```bash
export UE5_ROOT=/opt/UnrealEngine
chmod +x Scripts/CompilarLinux.sh Scripts/AbrirEditorLinux.sh
./Scripts/CompilarLinux.sh
```

## Generar materiales, Blueprints y mapa

Con el editor abierto y el C++ ya compilado:

1. Menu **Tools > Execute Python Script** o Output Log.
2. Ejecuta:

```
py "Content/Python/generar_assets_nexo.py"
```

El script crea materiales PBR/neon, Blueprints hijos y el mapa `/Game/Mapas/DistritoPuertoNeon`.

El slice tambien es jugable sin ese mapa: el GameMode usa `/Engine/Maps/Entry` y genera Puerto Neon al pulsar Play.

## Probar el vertical slice

1. Pulsa **Play**.
2. Apareces en la plaza de Puerto Neon, de noche, bajo lluvia, con el dron NEXO.
3. Sigue el rastreador: callejon bajo la autopista, terminal, decision F1/F2/F3, emboscada y extraccion a la plaza.
4. Prueba dash, parkour contra muros, cambio de camara, vehiculo cian junto a la plaza, inventario, implantes y el contrato de nodos.

## Comprobaciones de calidad

- Lumen ilumina calles con el neon.
- El asfalto se lee oscuro y humedo; el post-proceso tiene bloom y vignette.
- La lluvia cae alrededor del jugador y hay vapor bajo.
- El HUD muestra minimapa, brujula, mision, salud, energia y reputacion.
- NEXO orbita, ilumina y dispara a hostiles.
- La decision cambia mensajes de ciudad, reputacion y estado de alerta.

## Problemas frecuentes

- **No compila**: regenera archivos de proyecto (clic derecho en el `.uproject`) y confirma que el toolchain C++ esta instalado.
- **Pantalla negra**: espera la compilacion de shaders; Lumen tarda la primera vez.
- **Sin input**: el proyecto usa mapeos legacy en `DefaultInput.ini`. No borres esas entradas.
- **Python no encuentra clases**: compila C++ antes de generar Blueprints.
- **Rendimiento bajo**: baja `CantidadGotas` en `ANexoClimaDirector` o desactiva ray tracing de hardware.
