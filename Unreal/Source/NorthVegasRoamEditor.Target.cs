using UnrealBuildTool;
using System.Collections.Generic;

public class NorthVegasRoamEditorTarget : TargetRules
{
    public NorthVegasRoamEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_6;
        ExtraModuleNames.Add("NorthVegasRoam");
    }
}
