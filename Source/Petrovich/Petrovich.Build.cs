using UnrealBuildTool;
public class Petrovich : ModuleRules
{
	public Petrovich(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "AssetRegistry", "Slate", "SlateCore" });
	}
}
