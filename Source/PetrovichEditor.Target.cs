using UnrealBuildTool;
public class PetrovichEditorTarget : TargetRules
{
	public PetrovichEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Petrovich");
	}
}
