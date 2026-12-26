using UnrealBuildTool;
using System.Collections.Generic;

public class NexoCiudadTarget : TargetRules
{
	public NexoCiudadTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("NexoCiudad");
	}
}
