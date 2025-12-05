// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class NumbBall : ModuleRules
{
	public NumbBall(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			// initial modules
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			// ui related
			"UMG", "Slate", "SlateCore",
			
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });
		
		PublicIncludePaths.AddRange(new string[]
		{
			"NumbBall/Public/NumbBaseball",
			"NumbBall/Private/NumbBaseball",
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
