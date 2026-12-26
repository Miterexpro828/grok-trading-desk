# Direccion de arte — Puerto Neon

## Look

Metrópoli vertical en crepusculo y noche. Paleta dominante: grafito humedo, cian electrico, magenta de anuncio y ambar de sodio. El suelo es asfalto mojado; Lumen recoge el neon en charcos y fachadas.

## Motor

- Nanite para geometria de alto detalle cuando se importen kits de ciudad.
- Lumen para GI y reflejos en tiempo real.
- Virtual Shadow Maps.
- Sky Atmosphere + Exponential Height Fog volumetrico.
- Post-proceso: bloom alto, vignette, grano, franja cromatica leve, contraste frio.

`Config/DefaultEngine.ini` deja estos rasgos activos a nivel de proyecto.

## Materiales

| Material | Uso | Notas |
| --- | --- | --- |
| `M_AsfaltoMojado` | Calles | Roughness baja, reflejo de neon |
| `M_SuperficieNexo` | Fachadas | Hormigon oscuro PBR |
| `M_NeonNexo` | Cian | Emision alta |
| `M_NeonMagenta` | Anuncios | Emision alta |
| `M_NeonAmbar` | Farolas / senales | Emision media |
| `M_HologramaNexo` | Carteles | Translucido |
| `M_LluviaNexo` | Capa de lluvia | Custom HLSL |

Los shaders de referencia estan en `Shaders/` y `Content/Shaders/`.

## Clima

`ANexoClimaDirector` genera lluvia por instancias, vapor de alcantarilla, niebla volumetrica y un ciclo dia/noche acelerado. La hora inicial es 19:21, crepusculo urbano.

## Iluminacion de juego

Luces puntuales cian, magenta y ambar marcan plaza, callejon de mision, autopista y muelle. El dron NEXO aporta un foco volumetrico en zonas oscuras.

## Camara

Tercera persona con lag, offset de hombro y FOV dinamico al correr o entrar en combate. `V` cambia a primera persona.
