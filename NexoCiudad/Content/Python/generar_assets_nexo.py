# -*- coding: utf-8 -*-
"""Genera materiales, Blueprints y el mapa del vertical slice NEXO: Ciudad Vertical.

Ejecutar dentro del editor de Unreal Engine 5:
    py "Content/Python/generar_assets_nexo.py"
o desde Output Log:
    py generar_assets_nexo
"""

import unreal

ASSET_TOOLS = unreal.AssetToolsHelpers.get_asset_tools()
EDITOR_ASSETS = unreal.EditorAssetLibrary
MAT_LIB = unreal.MaterialEditingLibrary


def log(msg):
    unreal.log("[NEXO] " + str(msg))


def asegurar_carpeta(ruta):
    if not EDITOR_ASSETS.does_directory_exist(ruta):
        EDITOR_ASSETS.make_directory(ruta)


def crear_material(nombre, carpeta, color, emision=0.0, rugosidad=0.45, metalico=0.1, translucido=False):
    ruta = carpeta + "/" + nombre
    if EDITOR_ASSETS.does_asset_exist(ruta):
        return EDITOR_ASSETS.load_asset(ruta)

    factory = unreal.MaterialFactoryNew()
    material = ASSET_TOOLS.create_asset(nombre, carpeta, unreal.Material, factory)
    if not material:
        log("No se pudo crear " + nombre)
        return None

    if translucido:
        material.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
        material.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_DEFAULT_LIT)

    color_expr = MAT_LIB.create_material_expression(material, unreal.MaterialExpressionVectorParameter, -480, -80)
    color_expr.set_editor_property("parameter_name", "Color")
    color_expr.set_editor_property("default_value", unreal.LinearColor(color[0], color[1], color[2], 1.0))
    MAT_LIB.connect_material_property(color_expr, "", unreal.MaterialProperty.MP_BASE_COLOR)

    rough = MAT_LIB.create_material_expression(material, unreal.MaterialExpressionScalarParameter, -480, 80)
    rough.set_editor_property("parameter_name", "Roughness")
    rough.set_editor_property("default_value", rugosidad)
    MAT_LIB.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)

    metal = MAT_LIB.create_material_expression(material, unreal.MaterialExpressionScalarParameter, -480, 180)
    metal.set_editor_property("parameter_name", "Metallic")
    metal.set_editor_property("default_value", metalico)
    MAT_LIB.connect_material_property(metal, "", unreal.MaterialProperty.MP_METALLIC)

    if emision > 0.0:
        emis = MAT_LIB.create_material_expression(material, unreal.MaterialExpressionMultiply, -180, -200)
        fuerza = MAT_LIB.create_material_expression(material, unreal.MaterialExpressionScalarParameter, -480, -220)
        fuerza.set_editor_property("parameter_name", "EmissiveStrength")
        fuerza.set_editor_property("default_value", emision)
        MAT_LIB.connect_material_expressions(color_expr, "", emis, "A")
        MAT_LIB.connect_material_expressions(fuerza, "", emis, "B")
        MAT_LIB.connect_material_property(emis, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    MAT_LIB.recompile_material(material)
    EDITOR_ASSETS.save_asset(ruta)
    log("Material creado: " + ruta)
    return material


def crear_material_lluvia():
    ruta = "/Game/Materiales/M_LluviaNexo"
    if EDITOR_ASSETS.does_asset_exist(ruta):
        return EDITOR_ASSETS.load_asset(ruta)

    factory = unreal.MaterialFactoryNew()
    material = ASSET_TOOLS.create_asset("M_LluviaNexo", "/Game/Materiales", unreal.Material, factory)
    material.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)

    custom = MAT_LIB.create_material_expression(material, unreal.MaterialExpressionCustom, -200, 0)
    custom.set_editor_property("description", "NexoLluvia")
    custom.set_editor_property("code",
        "float2 uv = UV;\n"
        "uv.y += Time * Velocidad;\n"
        "uv.x += Time * Viento * 0.08;\n"
        "float n = frac(sin(dot(floor(uv * Densidad), float2(12.9898, 78.233))) * 43758.5453);\n"
        "float2 local = frac(uv * Densidad) - 0.5;\n"
        "float gota = smoothstep(0.04, 0.0, abs(local.x - (n - 0.5) * 0.6)) * smoothstep(0.5, 0.0, abs(local.y));\n"
        "return gota * step(0.4, n);\n"
    )
    custom.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT1)

    MAT_LIB.connect_material_property(custom, "", unreal.MaterialProperty.MP_OPACITY)
    MAT_LIB.connect_material_property(custom, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    MAT_LIB.recompile_material(material)
    EDITOR_ASSETS.save_asset(ruta)
    log("Material de lluvia creado")
    return material


def crear_blueprint(nombre, clase_padre, carpeta):
    ruta = carpeta + "/" + nombre
    if EDITOR_ASSETS.does_asset_exist(ruta):
        return EDITOR_ASSETS.load_asset(ruta)

    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", clase_padre)
    bp = ASSET_TOOLS.create_asset(nombre, carpeta, unreal.Blueprint, factory)
    if bp:
        EDITOR_ASSETS.save_asset(ruta)
        log("Blueprint creado: " + ruta)
    return bp


def crear_mapa():
    ruta = "/Game/Mapas/DistritoPuertoNeon"
    if EDITOR_ASSETS.does_asset_exist(ruta):
        log("El mapa ya existe")
        return

    unreal.EditorLevelLibrary.new_level(ruta)
    mundo = unreal.EditorLevelLibrary.get_editor_world()
    if mundo:
        unreal.EditorLevelLibrary.save_current_level()
        log("Mapa creado: " + ruta)


def main():
    log("Generando assets del vertical slice...")
    for carpeta in [
        "/Game/Materiales",
        "/Game/Blueprints",
        "/Game/Mapas",
        "/Game/UI",
        "/Game/Audio",
        "/Game/VFX",
        "/Game/Personajes",
        "/Game/Drones",
        "/Game/Vehiculos",
        "/Game/NPCs",
    ]:
        asegurar_carpeta(carpeta)

    crear_material("M_SuperficieNexo", "/Game/Materiales", (0.04, 0.045, 0.055), 0.0, 0.42, 0.18)
    crear_material("M_AsfaltoMojado", "/Game/Materiales", (0.02, 0.022, 0.025), 0.0, 0.08, 0.22)
    crear_material("M_NeonNexo", "/Game/Materiales", (0.05, 0.95, 1.0), 18.0, 0.18, 0.7)
    crear_material("M_NeonMagenta", "/Game/Materiales", (1.0, 0.08, 0.72), 18.0, 0.18, 0.7)
    crear_material("M_NeonAmbar", "/Game/Materiales", (1.0, 0.55, 0.08), 14.0, 0.2, 0.65)
    crear_material("M_HologramaNexo", "/Game/Materiales", (0.2, 0.85, 1.0), 10.0, 0.1, 0.0, True)
    crear_material("M_HormigonNexo", "/Game/Materiales", (0.08, 0.08, 0.09), 0.0, 0.7, 0.05)
    crear_material_lluvia()

    clases = {
        "BP_NexoPersonaje": "/Script/NexoCiudad.NexoPersonaje",
        "BP_NexoDron": "/Script/NexoCiudad.NexoDron",
        "BP_NexoGameMode": "/Script/NexoCiudad.NexoGameMode",
        "BP_NexoHUD": "/Script/NexoCiudad.NexoHUD",
        "BP_NexoEnemigo": "/Script/NexoCiudad.NexoEnemigo",
        "BP_NexoNPC": "/Script/NexoCiudad.NexoNPC",
        "BP_NexoVehiculo": "/Script/NexoCiudad.NexoVehiculo",
        "BP_NexoTerminal": "/Script/NexoCiudad.NexoTerminalHackeable",
        "BP_NexoClima": "/Script/NexoCiudad.NexoClimaDirector",
        "BP_NexoDistrito": "/Script/NexoCiudad.NexoGeneradorDistrito",
    }
    for nombre, ruta_clase in clases.items():
        clase = unreal.load_class(None, ruta_clase)
        if clase:
            crear_blueprint(nombre, clase, "/Game/Blueprints")
        else:
            log("Clase no encontrada (compila C++ primero): " + ruta_clase)

    crear_mapa()
    EDITOR_ASSETS.save_directory("/Game")
    log("Generacion terminada. Abre /Game/Mapas/DistritoPuertoNeon y pulsa Play.")


if __name__ == "__main__":
    main()
