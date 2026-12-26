# Blueprints

Todas las clases de gameplay son `Blueprintable` o estan expuestas a Blueprint. El script `Content/Python/generar_assets_nexo.py` crea hijos:

- `BP_NexoPersonaje`
- `BP_NexoDron`
- `BP_NexoGameMode`
- `BP_NexoHUD`
- `BP_NexoEnemigo`
- `BP_NexoNPC`
- `BP_NexoVehiculo`
- `BP_NexoTerminal`
- `BP_NexoClima`
- `BP_NexoDistrito`

## Flujo recomendado

1. Compila el modulo C++.
2. Ejecuta el script Python.
3. Abre cada Blueprint y ajusta mallas, Niagara, MetaSounds y valores.
4. Si cambias el GameMode por defecto, apunta `GlobalDefaultGameMode` a `BP_NexoGameMode`.

## Eventos utiles

- `UNexoSistemaMisiones::OnMisionActualizada`
- `ANexoTerminalHackeable::Hackear`
- `ANexoDron::EjecutarOrdenContextual`
- `UNexoComponenteHackeo` habilidades
- `UNexoGameInstance::AjustarReputacion`

El HUD del slice esta en C++ (`ANexoHUD`) para no depender de widgets UMG. Puedes sustituirlo por un `WBP_HUD_Nexo` mas adelante.
