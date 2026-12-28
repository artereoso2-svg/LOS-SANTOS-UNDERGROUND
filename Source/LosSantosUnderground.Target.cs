using UnrealBuildTool;

public class LosSantosUndergroundTarget : TargetRules
{
    public LosSantosUndergroundTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("LosSantosUnderground");
    }
}
