// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class UltraKill_LikeEditorTarget : TargetRules
{
	public UltraKill_LikeEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
  		DefaultBuildSettings = BuildSettingsVersion.V7;
  		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
		ExtraModuleNames.Add("UltraKill_Like");
	}
}
