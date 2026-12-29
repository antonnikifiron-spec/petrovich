using UnrealBuildTool;
public class PetrovichTarget : TargetRules
{
	public PetrovichTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Petrovich");
	}
}
