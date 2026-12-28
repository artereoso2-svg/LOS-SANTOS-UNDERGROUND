using UnrealBuildTool;

public class LosSantosUnderground : ModuleRules
{
    public LosSantosUnderground(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(
            new string[]
            {
                "Core",
                "CoreUObject",
                "Engine",
                "InputCore",
                "ChaosVehicles"
            }
        );
    }
}
