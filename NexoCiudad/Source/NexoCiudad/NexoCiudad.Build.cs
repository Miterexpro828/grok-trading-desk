using UnrealBuildTool;

public class NexoCiudad : ModuleRules
{
	public NexoCiudad(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicIncludePaths.AddRange(new string[]
		{
			"NexoCiudad",
			"NexoCiudad/Core",
			"NexoCiudad/Personaje",
			"NexoCiudad/Dron",
			"NexoCiudad/Combate",
			"NexoCiudad/Mundo",
			"NexoCiudad/Misiones",
			"NexoCiudad/RPG",
			"NexoCiudad/UI",
			"NexoCiudad/Audio",
			"NexoCiudad/Vehiculos"
		});

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"NavigationSystem",
			"GameplayTasks",
			"UMG",
			"Slate",
			"SlateCore",
			"Niagara"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"RenderCore",
			"RHI"
		});
	}
}
