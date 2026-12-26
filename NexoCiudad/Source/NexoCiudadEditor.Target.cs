using UnrealBuildTool;
using System.Collections.Generic;

public class NexoCiudadEditorTarget : TargetRules
{
	public NexoCiudadEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("NexoCiudad");
	}
}
