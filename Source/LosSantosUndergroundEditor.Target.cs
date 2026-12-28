using UnrealBuildTool;

public class LosSantosUndergroundEditorTarget : TargetRules
{
    public LosSantosUndergroundEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V4;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("LosSantosUnderground");
    }
}
