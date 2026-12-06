// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class UltraKill_Like : ModuleRules
{
	public UltraKill_Like(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
