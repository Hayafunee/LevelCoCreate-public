using UnrealBuildTool;

public class LevelCoCreateEditor : ModuleRules
{
    public LevelCoCreateEditor(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PrivateDependencyModuleNames.AddRange(new[]
        {
            "Core", "CoreUObject", "Engine", "LevelCoCreate", "Slate", "SlateCore", "WorkspaceMenuStructure"
        });
    }
}
